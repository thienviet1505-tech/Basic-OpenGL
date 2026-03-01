#version 330 core 
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 color;

// phóng to vật
//uniform float scale;

// vẽ 3D
uniform mat4 camMatrix;

void main()
{
  // gl_Position = (aPos.x*(1+scale), aPos.y*(1+scale), aPos.z*(1+scale), 1.0);
  gl_Position = camMatrix * vec4(aPos,1.0);
  color = aColor;
}