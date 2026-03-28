#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D diffTexture;

// NOWY UNIFORM: Jeœli alpha > 0, to u¿ywamy tego koloru zamiast obliczeñ
uniform vec4 overrideColor; 

uniform vec4 tintColor;

void main()
{
    
    if (overrideColor.a > 0.0) {
        FragColor = overrideColor;
        return;
    }

    vec4 texColor = texture(diffTexture, TexCoord);

    FragColor = vec4(texColor.rgb * tintColor.rgb, 1.0);
}