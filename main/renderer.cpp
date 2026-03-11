#include "renderer.hpp"

void draw_scene(
    const State_& state,
    const Mat44f& world2camera,
    const Mat44f& projection,
    const Vec3f& cameraPos,
    const SceneAssets& assets
) {
    Vec3f pointLight1Pos = {
        state.animation.currentShipPos.x + 5.f,
        state.animation.currentShipPos.y + 5.f,
        state.animation.currentShipPos.z
    };
    Vec3f pointLight2Pos = {
        state.animation.currentShipPos.x - 5.f,
        state.animation.currentShipPos.y + 5.f,
        state.animation.currentShipPos.z
    };
    Vec3f pointLight3Pos = {
        state.animation.currentShipPos.x - 5.f,
        state.animation.currentShipPos.y + 8.f,
        state.animation.currentShipPos.z + 5.f
    };

    upload_lighting(
        *state.textureProg, 
        state, 
        cameraPos, 
        pointLight1Pos, 
        pointLight2Pos, 
        pointLight3Pos
    );

    Mat44f landscape2world = kIdentity44f; // for landscape
    Mat44f landscapeMVP = projection * world2camera * landscape2world;
    Mat33f landscapeNormalMatrix = mat44_to_mat33(transpose(invert(landscape2world)));

    glUniformMatrix4fv(0, 1, GL_TRUE, landscapeMVP.v);
    glUniformMatrix3fv(1, 1, GL_TRUE, landscapeNormalMatrix.v);
    glUniformMatrix4fv(2, 1, GL_TRUE, landscape2world.v);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, assets.landscapeTex);

    glBindVertexArray(assets.landscapeVAO);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDrawArrays(GL_TRIANGLES, 0, assets.landscapeCount);

    upload_lighting(*state.nonTextureProg, state, cameraPos, pointLight1Pos, pointLight2Pos, pointLight3Pos);

    Vec3f launchpads[2] = {
        { -60.f, -1.f, -65.f },
        { 40.f, -1.f, 45.f }
    };

    for (Vec3f p : launchpads) {
        Mat44f launchpad2world = make_translation(p) * make_scaling(8.f, 8.f, 8.f);
        Mat44f launchpadMVP = projection * world2camera * launchpad2world;
        Mat33f launchpadNormalMatrix = mat44_to_mat33(transpose(invert(launchpad2world)));

        glUniformMatrix4fv(0, 1, GL_TRUE, launchpadMVP.v);
        glUniformMatrix3fv(1, 1, GL_TRUE, launchpadNormalMatrix.v);
        glUniformMatrix4fv(2, 1, GL_TRUE, launchpad2world.v);

        glBindVertexArray(assets.landingPadVAO);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glDrawArrays(GL_TRIANGLES, 0, assets.padCount);
    }

    Mat44f ship2world =
        make_translation(state.animation.currentShipPos) *
        make_rotation_y(state.animation.spaceshipYaw) *
        make_rotation_x(-(state.animation.spaceshipPitch - std::numbers::pi_v<float> / 2)) *
        make_scaling(2.f, 2.f, 2.f);

    Mat44f shipMvp = projection * world2camera * ship2world;
    Mat33f shipNormal = mat44_to_mat33(transpose(invert(ship2world)));

    glUniformMatrix4fv(0, 1, GL_TRUE, shipMvp.v);
    glUniformMatrix3fv(1, 1, GL_TRUE, shipNormal.v);
    glUniformMatrix4fv(2, 1, GL_TRUE, ship2world.v);

    glBindVertexArray(assets.spaceshipVAO);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDrawArrays(GL_TRIANGLES, 0, assets.spaceshipCount);
}

void render_view(
    State_& state,
    int viewportX, int viewportY, int viewportWidth, int viewportHeight,
    int cameraMode,
    GLuint particleTexture,
    GLuint particleVao,
    SceneAssets const& assets
) {
    float aspectRatio = float(viewportWidth) / float(viewportHeight);

    CameraResults camResults = get_camera_vectors_for_mode(state, cameraMode);

    Mat44f world2camera = compute_view_matrix(
        camResults.camVectors,
        camResults.cameraPosition
    );

    Mat44f projection = make_perspective_projection(
        90.f * std::numbers::pi_v<float> / 180.f,
        aspectRatio,
        0.1f, 100.0f
    );

    glViewport(viewportX, viewportY, viewportWidth, viewportHeight);
    draw_scene(state, world2camera, projection, camResults.cameraPosition, assets);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);
    render_particles(state, world2camera, projection, particleTexture, particleVao);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}