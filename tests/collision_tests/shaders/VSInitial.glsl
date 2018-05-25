
#version 330 core

//uniform mat3 projectionMatrix;
layout (location = 0) in vec2 inPosition;
out vec2 vDirection;

void main() {
  vec2 newPos = inPosition + vec2(0.0, 0.0);
  vec2 newDirection = normalize(vec2(1.0, 1.0));
  gl_Position = vec4(newPos,0.0,1.0);
  vDirection = normalize(newDirection);
}
