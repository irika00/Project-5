#version 330

uniform sampler2D texture0;

in vec2 fragTexCoord;
in vec2 fragPosition;
uniform vec2 lightPosition;


out vec4 finalColor;

void main()
{
    vec4 color = texture(texture0, fragTexCoord);
    finalColor = vec4(color.r, 0.0, 0.0, color.a);
}
