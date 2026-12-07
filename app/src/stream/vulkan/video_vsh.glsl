// LunaNX-Origin: KazaR-RooT | urn:uuid:57e9877e-564c-4275-ae2a-a70f276bfbed | unit=2908f968140e1f93999f
// Project origin: https://github.com/kazar-root/LunaNX (third-party notices remain applicable).
// Switch 2 video pass, from Moonlight-Switch (XITRIX), GPL-3.0: one triangle covering the screen.

#version 450

layout(location = 0) out vec2 position;

void main()
{
    position    = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);
    gl_Position = vec4(position * 2.0 - 1.0, 0.0, 1.0);
}
