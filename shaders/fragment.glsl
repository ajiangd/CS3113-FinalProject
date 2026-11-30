#version 330

const float LOW_DANGER = 0.5;
const float HIGH_DANGER = 0.75;
const float SCREEN_WIDTH = 1000.0;
const float SCREEN_HEIGHT = 600.0;
const vec3 DANGER_RED = vec3(1.0, 0.05, 0.05);

uniform sampler2D texture0;
uniform float danger;
uniform float time;

in vec2 fragTexCoord;
in vec2 fragPosition;
in vec4 fragColor;

out vec4 finalColor;

void main()
{
    vec4 color = texture(texture0, fragTexCoord) * fragColor;
    float width = 0.0;
    float strength = 0.0;
    float speed = 0.0;

    if (danger >= HIGH_DANGER)
    {
        width = 150.0;
        strength = 1.0;
        speed = 9.0;
    }
    else if (danger >= LOW_DANGER)
    {
        width = 90.0;
        strength = 0.7;
        speed = 4.0;
    }
    else
    {
        finalColor = color;
        return;
    }

    float edgeDistance = min(min(fragPosition.x, SCREEN_WIDTH - fragPosition.x), min(fragPosition.y, SCREEN_HEIGHT - fragPosition.y));
    float edge = clamp(1.0 - edgeDistance / width, 0.0, 1.0);
    float pulse = 0.6 + 0.4 * sin(time * speed);

    finalColor = vec4(mix(color.rgb, DANGER_RED, edge * edge * strength * pulse), color.a);
}