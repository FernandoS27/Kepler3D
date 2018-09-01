
#version 330 core

uniform mat4 ProjectionMatrix;
uniform mat4 ViewMatrix;
uniform mat4 ModelMatrix;
uniform mat4 ShapeMatrix;

uniform float boxLength;
uniform float boxWidth;
uniform float boxHeight;

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;

out vec4 Position;
out vec3 Normal;

void main() {
    vec4 boxVec = vec4(boxLength, boxHeight, boxWidth, 1.0);
    vec4 newPos = ProjectionMatrix * ViewMatrix * ModelMatrix * ShapeMatrix * (boxVec * vec4(inPosition, 1.0));
    vec3 newNormal = (ModelMatrix * ShapeMatrix * vec4(inNormal, 0.0)).xyz;
    normalize(newNormal);
    Position = newPos;
    Normal = newNormal;
    gl_Position = newPos;
}
