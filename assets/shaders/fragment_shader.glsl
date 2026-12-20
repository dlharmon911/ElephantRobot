#version 330 core // Or #ifdef GL_ES for WebGL / Shadertoy

out vec4 FragColor;

in vec2 vTexCoord;          // Normalized texture coordinates (0.0 to 1.0)
in vec4 vColor;             // Vertex color (if needed)
uniform sampler2D al_tex;

uniform sampler2D uTexture;    // Reveal texture (under mouse)
uniform vec2 uMouse;        // Mouse position in display coordinates, top-left origin
uniform vec2 uResolution;   // Display dimensions in pixels (width, height)
uniform float uScale;       // Zoomed reference bitmap height in pixels

// Circle properties (in normalized bitmap height units)
uniform float uRadius;      // e.g., 0.25
uniform float uFade;        // e.g., 0.10 (width of the soft edge)

void main() 
{
    // 1. Sample both textures
    vec4 color1 = texture(al_tex, vTexCoord);
    vec4 color2 = texture(uTexture, vTexCoord);

    vec2 mouse = vec2(uMouse.x, uResolution.y - uMouse.y);
    float dist = distance(gl_FragCoord.xy, mouse) / uScale;

    // 4. Create a smooth fade mask (1.0 inside the circle, 0.0 outside)
    float mask = 1.0 - smoothstep(uRadius, uRadius + uFade, dist);

    // 5. Blend the two textures based on the mask
    FragColor = mix(color1, color2, mask);
}
