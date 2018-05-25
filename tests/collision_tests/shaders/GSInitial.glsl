#version 330 core

#define PI 3.1415
#define SIDES 3
#define RADIUS 0.5f

layout(points) in;
layout(line_strip, max_vertices = 30) out;

in vec2 vDirection[];


void main()
{

  vec2 initialPosition = (gl_in[0].gl_Position).xy;
  gl_Position = vec4(initialPosition, 0.0f, 1.0f);
  //EmitVertex();

  float initialAngle = atan(vDirection[0].y, vDirection[0].x);

  float alpha = 2*PI / SIDES;

  for(int i = 0; i <= SIDES; i++) {
    gl_Position = vec4(initialPosition + vec2(RADIUS*cos(initialAngle), RADIUS*sin(initialAngle)), 0.0f, 1.0f);
    EmitVertex();

    initialAngle += alpha;
  }

  gl_Position = vec4(initialPosition, 0.0f, 1.0f);
  //EmitVertex();

  EndPrimitive();
}
