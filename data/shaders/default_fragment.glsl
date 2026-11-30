#version 330 core

uniform vec2 uMouse;
uniform vec2 uResolution;
uniform float uZoom;

out vec4 FragColor;

vec3 BG = vec3(0.05, 0.05, 0.05);
vec3 FG = vec3(0.0, 1.0, 0.0);
vec3 WHITE = vec3(1.0);

float SoftMax(float a, float b, float k)
{
	return log(exp(k * a) + exp(k * b)) / k;
}

float SoftMin(float a, float b, float k)
{
	return -SoftMax(-a, -b, k);
}

float SoftMinValue(float a, float b, float k)
{
	float h = exp(-b * k) / (exp(-a * k) + exp(-b * k));
	return h;
}

vec3 DrawGrid(vec3 color, vec3 lineColor, float cellSpacing, float lineWidth)
{
	vec2 center = (gl_FragCoord.xy / uResolution) - 0.5;
	vec2 cells = abs(fract(center * uResolution / cellSpacing) - 0.5);
	float distToEdge = (0.5 - max(cells.x, cells.y)) * cellSpacing;
	float lines = smoothstep(0.0, lineWidth, distToEdge);

	color = mix(lineColor, color, lines);

	return color;
}

float SD_Squircle(vec2 p, float r)
{
	// x^4 + y^4 = r^4

	// Circle:
	// length(p) - r; -> sqrt(p.x^2 + p.y^) - r
	
	float px = pow(abs(p.x), 4.0);
	float py = pow(abs(p.y), 4.0);


	float d = pow(px + py, 1.0 / 4.0) - r;
	return d;
}

void main()
{
	vec2 uv = gl_FragCoord.xy / uResolution;
	vec2 pixel_coord = (uv - 0.5) * uResolution;
	vec2 mouse = uMouse.xy / uResolution;
	vec2 mpos = (uv - mouse) * uResolution;


	vec3 color = BG;


	float d = SD_Squircle(mpos, 200.0 * uZoom);
	float mdist = SD_Squircle(mpos, 200.0 * uZoom);

	vec3 nohover = FG;

	vec3 fg_color = mix(mix(WHITE, FG, 0.7), FG, smoothstep(0.0, 1.0, SoftMinValue(d, mdist, 0.05)));


	float edge = 1.0 - exp(-d*d*0.01);

	vec3 grid = DrawGrid(BG, fg_color, 100.0, 1.0);


	color = mix(vec3(0.0), color, edge); 

	float fg_amount = smoothstep(0.0, 10.0, d);

	fg_amount = pow(fg_amount, 0.25);

	color = mix(fg_color, color, fg_amount);



	color = mix(grid, color, smoothstep(0.0, 1.0, d));

	float glow = smoothstep(0.0, 32.0, abs(d));
	glow = 1.0 - pow(glow, 0.125);

	color += glow*fg_color;

	FragColor = vec4(color, 1.0);
}
