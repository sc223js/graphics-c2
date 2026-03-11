#include "simple_mesh.hpp"

SimpleMeshData concatenate(SimpleMeshData aM, SimpleMeshData const& aN)
{
    aM.positions.insert(aM.positions.end(), aN.positions.begin(), aN.positions.end());
    aM.colors.insert(aM.colors.end(), aN.colors.begin(), aN.colors.end());
    aM.normals.insert(aM.normals.end(), aN.normals.begin(), aN.normals.end());

    aM.ambient.insert(aM.ambient.end(), aN.ambient.begin(), aN.ambient.end());
    aM.specular.insert(aM.specular.end(), aN.specular.begin(), aN.specular.end());
    aM.shininess.insert(aM.shininess.end(), aN.shininess.begin(), aN.shininess.end());
    return aM;
}


GLuint create_vao(SimpleMeshData const& aMeshData)
{
    GLuint vao = 0;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    GLuint positionVBO = 0;
    glGenBuffers(1, &positionVBO);
    glBindBuffer(GL_ARRAY_BUFFER, positionVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        aMeshData.positions.size() * sizeof(Vec3f),
        aMeshData.positions.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        0,
        nullptr 
    );
    glEnableVertexAttribArray(0);

    GLuint colorVBO = 0;
    glGenBuffers(1, &colorVBO);
    glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        aMeshData.colors.size() * sizeof(Vec3f),
        aMeshData.colors.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        1,      
        3,         
        GL_FLOAT,   
        GL_FALSE,  
        0,            
        nullptr
    );
    glEnableVertexAttribArray(1);

    GLuint normalsVBO = 0;
    glGenBuffers(1, &normalsVBO);
    glBindBuffer(GL_ARRAY_BUFFER, normalsVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        aMeshData.normals.size() * sizeof(Vec3f),
        aMeshData.normals.data(),
        GL_STATIC_DRAW
    );
    glVertexAttribPointer(
        2,     
        3,
        GL_FLOAT, 
        GL_FALSE,
        0, 
        nullptr
    );
    glEnableVertexAttribArray(2);

    GLuint texCoordVBO = 0;
    glGenBuffers(1, &texCoordVBO);
    glBindBuffer(GL_ARRAY_BUFFER, texCoordVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        aMeshData.texcoords.size() * sizeof(Vec2f),
        aMeshData.texcoords.data(),
        GL_STATIC_DRAW
    );
    glVertexAttribPointer(
        3,
        2,
        GL_FLOAT,
        GL_FALSE,
        0,
        nullptr
    );
    glEnableVertexAttribArray(3);

    GLuint ambientVBO = 0;
    glGenBuffers(1, &ambientVBO);
    glBindBuffer(GL_ARRAY_BUFFER, ambientVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        aMeshData.ambient.size() * sizeof(Vec3f),
        aMeshData.ambient.data(),
        GL_STATIC_DRAW
    );
    glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(4);

    GLuint specularVBO = 0;
    glGenBuffers(1, &specularVBO);
    glBindBuffer(GL_ARRAY_BUFFER, specularVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        aMeshData.specular.size() * sizeof(Vec3f),
        aMeshData.specular.data(),
        GL_STATIC_DRAW
    );
    glVertexAttribPointer(5, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(5);

    GLuint shininessVBO = 0;
    glGenBuffers(1, &shininessVBO);
    glBindBuffer(GL_ARRAY_BUFFER, shininessVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        aMeshData.shininess.size() * sizeof(float),
        aMeshData.shininess.data(),
        GL_STATIC_DRAW
    );
    glVertexAttribPointer(6, 1, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(6);

    glBindVertexArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);


    return vao;
}

