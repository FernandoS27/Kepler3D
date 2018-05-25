#version 330 core

layout(points) in;
layout(triangle_strip, max_vertices = 36) out;

uniform mat4 ProjectionMatrix;
uniform mat4 ViewMatrix;
uniform mat4 ModelMatrix;
uniform mat4 ShapeMatrix;

uniform float boxLength;
uniform float boxWidth;
uniform float boxHeight;

void main()
{

  vec4 initialPosition = vec4((gl_in[0].gl_Position).xyz, 0.0f);
  float hl = boxLength * 0.5f;
  float hw = boxWidth * 0.5f;
  float hh = boxHeight * 0.5f;
  mat4 TransM = ProjectionMatrix * ViewMatrix * ModelMatrix * ShapeMatrix;

  // First Face

  gl_Position = TransM * (vec4(hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, -hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(-hl, -hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, -hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();


  // Second face

  gl_Position = TransM * (vec4(hl, hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(-hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();


  // third Face

  gl_Position = TransM * (vec4(-hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, -hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(-hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  // fourth Face

  gl_Position = TransM * (vec4(hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, -hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  // fith Face

  gl_Position = TransM * (vec4(hl, -hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, -hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(-hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, -hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, -hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  // sixth Face

  gl_Position = TransM * (vec4(hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(-hl, hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

  gl_Position = TransM * (vec4(-hl, hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, hw, hh, 1.0f) + initialPosition);
  EmitVertex();

  gl_Position = TransM * (vec4(hl, hw, -hh, 1.0f) + initialPosition);
  EmitVertex();

  EndPrimitive();

}
