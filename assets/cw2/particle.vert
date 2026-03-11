#version 430
layout(location = 0) in vec3 iPosition;

layout( location = 0 ) uniform mat4 uProjCameraWorld;;
layout( location = 1 ) uniform float pointSize;

void main()
{

	vec4 clip = uProjCameraWorld * vec4(iPosition, 1.0);

	gl_Position = clip;
    gl_PointSize = pointSize / clip.w;
}
