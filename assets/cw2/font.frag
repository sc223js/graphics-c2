#version 430
in vec2 TexCoord;
out vec4 color;

uniform sampler2D text;
uniform vec3 textColor;

void main()
{
    float alpha = texture(text, TexCoord).r;
    color = vec4(textColor, alpha);
}



