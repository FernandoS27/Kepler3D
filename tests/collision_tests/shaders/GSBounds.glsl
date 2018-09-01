#version 330 core

layout(points) in;
layout(line_strip, max_vertices = 30) out;

uniform mat4 ProjectionMatrix;
uniform mat4 ViewMatrix;
uniform mat4 ModelMatrix;

uniform vec4 MinBounds;
uniform vec4 MaxBounds;

void main()
{

  vec4 initialPosition = vec4((gl_in[0].gl_Position).xyz, 0.0f);
  mat4 TransM = ProjectionMatrix * ViewMatrix * ModelMatrix;
  vec3 m1 = MinBounds.xyz;
  vec3 m2 = MaxBounds.xyz;
  gl_Position = TransM * (vec4(m1.x, m1.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m1.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m2.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m2.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m1.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(m1.x, m1.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m1.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m1.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m1.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m1.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(m1.x, m1.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m1.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m2.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m2.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m1.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(m2.x, m2.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m2.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m1.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m1.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m2.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(m2.x, m2.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m2.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m2.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m1.x, m2.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m2.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(m2.x, m2.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m2.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m1.y, m1.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m1.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(m2.x, m2.y, m2.z, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

}
