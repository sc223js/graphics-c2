#version 430

layout( location = 0 ) in vec3 iPosition;
layout( location = 1 ) in vec3 iColor;
layout (location = 2) in vec3 iNormal;
layout (location = 3) in vec2 iTexCoord; 
layout( location = 4 ) in vec3 iAmbient;
layout( location = 5 ) in vec3 iSpecular;
layout( location = 6 ) in float iShininess;

layout( location = 0 ) uniform mat4 uProjCameraWorld;
layout (location = 1) uniform mat3 uNormalMatrix;
layout( location = 2 ) uniform mat4 uModelMatrix;

out vec3 v2fColor;
out vec3 v2fNormal;
out vec2 v2fTexCoord; 
out vec3 v2fKs;
out vec3 v2fKa;  
out float v2fShininess;
out vec3 v2fPosition;

void main()
{
	v2fColor = iColor;
	v2fNormal = normalize(uNormalMatrix * iNormal);
	v2fTexCoord = iTexCoord;
    v2fKs         = iSpecular;
    v2fKa         = iAmbient;
    v2fShininess  = iShininess;

    v2fPosition   = (uModelMatrix * vec4(iPosition, 1.0)).xyz;

	gl_Position = uProjCameraWorld * vec4( iPosition, 1.0 );

}
