#version 330 core

layout(points) in;
layout(triangle_strip, max_vertices = 256) out;

uniform mat4 ProjectionMatrix;
uniform mat4 ViewMatrix;
uniform mat4 ModelMatrix;
uniform mat4 ShapeMatrix;

uniform float capsuleRadius;
uniform float capsuleLength;

#define PI 3.14159f
#define HSEGMENTS 7
#define VSEGMENTS 3

void main()
{

  vec4 initialPosition = vec4((gl_in[0].gl_Position).xyz, 0.0f);
  mat4 TransM = ProjectionMatrix * ViewMatrix * ModelMatrix * ShapeMatrix;

  float deltaH = 2.0f * PI / HSEGMENTS;
  float deltaV = 0.5 * PI / VSEGMENTS;

  // Top

  float alpha = 0.f;
  for (int i = 0; i < HSEGMENTS; i++) {
      gl_Position = TransM * (vec4(0.f, capsuleRadius, 0.0, 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(capsuleRadius*cos(alpha)*sin(deltaV), capsuleRadius*cos(deltaV), capsuleRadius*sin(alpha)*sin(deltaV), 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(capsuleRadius*cos(alpha + deltaH)*sin(deltaV), capsuleRadius*cos(deltaV), capsuleRadius*sin(alpha + deltaH)*sin(deltaV), 1.0f) + initialPosition);
      EmitVertex();

      EndPrimitive();
      alpha += deltaH;
  }

  // Middle

  float beta = deltaV;
  for (int i = 1; i < VSEGMENTS - 1; i++) {
      alpha = 0.f;
      for (int i = 0; i < HSEGMENTS; i++) {
          gl_Position = TransM * (vec4(capsuleRadius*cos(alpha)*sin(beta), capsuleRadius*cos(beta), capsuleRadius*sin(alpha)*sin(beta), 1.0f) + initialPosition);
          EmitVertex();

          gl_Position = TransM * (vec4(capsuleRadius*cos(alpha)*sin(beta + deltaV), capsuleRadius*cos(beta  + deltaV), capsuleRadius*sin(alpha)*sin(beta  + deltaV), 1.0f) + initialPosition);
          EmitVertex();

          gl_Position = TransM * (vec4(capsuleRadius*cos(alpha + deltaH)*sin(beta + deltaV), capsuleRadius*cos(beta  + deltaV), capsuleRadius*sin(alpha + deltaH)*sin(beta  + deltaV), 1.0f) + initialPosition);
          EmitVertex();

          EndPrimitive();

          gl_Position = TransM * (vec4(capsuleRadius*cos(alpha + deltaH)*sin(beta + deltaV), capsuleRadius*cos(beta  + deltaV), capsuleRadius*sin(alpha + deltaH)*sin(beta  + deltaV), 1.0f) + initialPosition);
          EmitVertex();

          gl_Position = TransM * (vec4(capsuleRadius*cos(alpha + deltaH)*sin(beta), capsuleRadius*cos(beta), capsuleRadius*sin(alpha + deltaH)*sin(beta), 1.0f) + initialPosition);
          EmitVertex();

          gl_Position = TransM * (vec4(capsuleRadius*cos(alpha)*sin(beta), capsuleRadius*cos(beta), capsuleRadius*sin(alpha)*sin(beta), 1.0f) + initialPosition);
          EmitVertex();

          EndPrimitive();

          alpha += deltaH;
      }
      beta += deltaV;
  }


  // Bottom

  alpha = 0.f;
  for (int i = 0; i < HSEGMENTS; i++) {

      gl_Position = TransM * (vec4(capsuleRadius*cos(alpha)*sin(deltaV), -capsuleRadius*cos(deltaV), capsuleRadius*sin(alpha)*sin(deltaV), 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(capsuleRadius*cos(alpha + deltaH)*sin(deltaV), -capsuleRadius*cos(deltaV), capsuleRadius*sin(alpha + deltaH)*sin(deltaV), 1.0f) + initialPosition);
      EmitVertex();

      gl_Position = TransM * (vec4(0.f, -capsuleRadius, 0.0, 1.0f) + initialPosition);
      EmitVertex();

      EndPrimitive();
      alpha += deltaH;
  }

}
