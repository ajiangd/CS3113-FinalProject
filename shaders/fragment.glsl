#version 330

const float LOW_DANGER = 0.5;
const float HIGH_DANGER = 0.75;
const float SCREEN_WIDTH = 1000.0;
const float SCREEN_HEIGHT = 600.0;
const vec3 DANGER_RED = vec3(1.0, 0.05, 0.05); // red: 1.0, green: 0.05, blue: 0.05

uniform sampler2D texture0; // the image being drawn
uniform float danger; // from getDanger() in Scene.cpp
uniform float time; // how long the day has been running. from mAnimationTime

// inputs from the vertex shader
in vec2 fragTexCoord; // spot in the image
in vec2 fragPosition; // pixel position on screen
in vec4 fragColor; // tint color

out vec4 finalColor;

void main()
{
    vec4 color = texture(texture0, fragTexCoord) * fragColor; // original color with tint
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
        finalColor = color; // original color
        return;
    }

    float edgeDistance = min(min(fragPosition.x, SCREEN_WIDTH - fragPosition.x), min(fragPosition.y, SCREEN_HEIGHT - fragPosition.y)); // how far is pixel from nearest edge of screen
    float edge = max(1.0 - edgeDistance / width, 0.0); // 1 at the edge, 0 past the border. edge is most vibrant
    float pulse = 0.6 + 0.4 * sin(time * speed); // sin wave for flashing

    float amount = edge * edge * strength * pulse; // how red the pixel gets

    finalColor = vec4(color.rgb + (DANGER_RED - color.rgb) * amount, color.a); // move from original color toward red by amount
}