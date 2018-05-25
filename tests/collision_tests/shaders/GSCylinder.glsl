#version 330 core

layout(points) in;
layout(triangle_strip, max_vertices = 256) out;

uniform mat4 ProjectionMatrix;
uniform mat4 ViewMatrix;
uniform mat4 ModelMatrix;
uniform mat4 ShapeMatrix;

uniform float cylinderRadius;
uniform float cylinderLength;

#define PI 3.14159f
#define HSEGMENTS 12

void main()
{

  vec4 initialPosition = vec4((gl_in[0].gl_Position).xyz, 0.0f);
  mat4 TransM = ProjectionMatrix * ViewMatrix * ModelMatrix * ShapeMatrix;
  float hl = cylinderLength*0.5;
  float delta = 2.0f * PI / HSEGMENTS;

  // Top

  float alpha = 0.f;
  for (int i = 0; i < HSEGMENTS; i++) {
      gl_Position = TransM * (vec4(0.f, hl, 0.0, 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha), hl, cylinderRadius*sin(alpha), 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha + delta), hl, cylinderRadius*sin(alpha + delta), 1.0f) + initialPosition);
      EmitVertex();

      EndPrimitive();
      alpha += delta;
  }

  // Middle

  alpha = 0.f;
  for (int i = 1; i < HSEGMENTS - 1; i++) {

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha), hl, cylinderRadius*sin(alpha), 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha), -hl, cylinderRadius*sin(alpha), 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha + delta), -hl, cylinderRadius*sin(alpha + delta), 1.0f) + initialPosition);
      EmitVertex();

      EndPrimitive();

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha + delta), -hl, cylinderRadius*sin(alpha + delta), 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha + delta), hl, cylinderRadius*sin(alpha + delta), 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha), hl, cylinderRadius*sin(alpha), 1.0f) + initialPosition);
      EmitVertex();

      EndPrimitive();
      alpha += delta;
  }


  // Bottom

  alpha = 0.f;
  for (int i = 0; i < HSEGMENTS; i++) {
      gl_Position = TransM * (vec4(0.f, -hl, 0.0, 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha), -hl, cylinderRadius*sin(alpha), 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(cylinderRadius*cos(alpha + delta), -hl, cylinderRadius*sin(alpha + delta), 1.0f) + initialPosition);
      EmitVertex();

      EndPrimitive();
      alpha += delta;
  }

}
