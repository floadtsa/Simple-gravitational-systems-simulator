#pragma once


inline const char* imCpShader = R"(
#version 430 core
layout(local_size_x = 16, local_size_y = 16) in;
layout(rgba8, binding = 0) uniform image2D tex;
uniform float scale;
uniform vec2 object_pos;
uniform vec4 point_color;
void main() 
{
	ivec2 pixel = ivec2(gl_GlobalInvocationID.xy);
	if (pixel.x >= imageSize(tex).x || pixel.y >= imageSize(tex).y)
    	return;
	vec2 p = vec2(pixel);
	//because center of pixel at 0.5
	if(distance(p, object_pos) < scale)
		imageStore(tex, pixel, point_color);
}
)";

inline const char* imVxShader = R"(
#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
out vec2 fragUV;
void main() 
{
	fragUV = aUV;
    gl_Position = vec4(aPos, 0, 1);
}
)";

inline const char* imFgShader = R"(
#version 330 core
out vec4 FragColor;
in vec2 fragUV;
uniform sampler2D tex;
void main() 
{
    FragColor = texture(tex, fragUV);
}
)";


inline const char* pmVxShader = R"(
#version 330 core
layout(location = 0) in vec2 aPos;
void main() 
{
    gl_Position = vec4(aPos, 0, 1);
}
)";

inline const char* pmFgShader = R"(
#version 330 core
out vec4 FragColor;
uniform vec2 center;
uniform float radius;
uniform vec4 color;
void main() 
{
    vec2 d = gl_FragCoord.xy - center;
    float inside = step(dot(d, d), radius * radius);
    FragColor = color * inside;
}
)";
