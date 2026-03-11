#version 430

layout (binding = 1) uniform sampler2D particleTexture;

out vec4 oColor;

void main()
{
    vec4 texColor = texture(particleTexture, gl_PointCoord);

    oColor = texColor;
}



