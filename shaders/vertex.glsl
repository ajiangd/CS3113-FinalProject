#version 330

// inputs
in vec2 vertexTexCoord;
in vec3 vertexPosition;
in vec4 vertexColor; 

// outputs
out vec2 fragTexCoord; // spot
out vec2 fragPosition; // pixel
out vec4 fragColor; // tint color

uniform mat4 mvp; // screen position to GPU coordinate

void main()
{
    fragTexCoord = vertexTexCoord; // pass in image coord unchanged
    fragPosition = vertexPosition.xy; // pass in screen pos
    fragColor = vertexColor;
    gl_Position = mvp * vec4(vertexPosition, 1.0); // final position on screen
}