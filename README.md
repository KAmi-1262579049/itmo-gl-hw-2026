# HW2 — Morphing and SSAO

C++17, Qt 6, OpenGL 3.3 Core, GLSL 330. Based on the teacher's feature/gltf-model branch. The bundled TinyGLTF loader loads two original binary glTF 2.0 models (GLB). The cube has 32 subdivisions per face. The room contains walls, columns, a pedestal and boxes. `generate_models.py` regenerates both assets with Python 3; Python is not needed to build or run.

## Build
Install Qt 6 Desktop (MinGW or MSVC with matching compiler), CMake and Ninja. Open CMakeLists.txt in Qt Creator, select the Desktop Kit, Configure Project, Ctrl+R. Alternatively run `cmake -S . -B build -DCMAKE_PREFIX_PATH=<Qt kit path>` then `cmake --build build --config Release`.

## Controls
Click the viewport for keyboard focus. WASD moves, Space/Ctrl moves vertically, Shift accelerates, right mouse rotates, wheel changes FOV. Reset camera restores the initial view. Sliders adjust morph, directional and spot intensity, spot cone, shininess, SSAO sample count, radius, bias, strength and bilateral filter parameters. Select Final scene, SSAO buffer, Depth buffer or Normal buffer. Disable SSAO to compare the final scene.

## Rendering
1. Geometry pass: vertex shader maps cube coordinates to a sphere using the supplied cube-to-sphere formula and interpolates with morph. Normals are transformed using finite-difference tangents. Fragment shader computes Phong directional and spot lighting, writing direct light, ambient light and view-space normals to separate textures plus hardware depth.
2. SSAO: reconstruct view-space positions from depth using inverse projection and homogeneous division. Rotate a deterministic hemisphere kernel around the normal; project samples and compare reconstructed depths with bias and range weighting.
3. Bilateral blur: weights depend on spatial distance, reconstructed depth and normal similarity.
4. Final pass: multiply ambient illumination by filtered AO, add direct light, gamma correct; optional debug buffers.

## Manual acceptance checks
- Morph 0 and 1 show cube and sphere; intermediate values are continuous.
- Both lights independently change illumination; cone and shininess change the result.
- Camera responds to all controls and viewport resizing.
- SSAO on/off changes contact shading at the pedestal, columns and walls.
- Samples, radius, bias, blur and depth sigma affect the SSAO buffer.
- Debug modes display grayscale AO/depth and encoded normals.

Build and visual checks must be performed on a machine with Qt 6 and OpenGL 3.3. The original loader is retained for the bundled indexed, tightly packed models; it is not a general-purpose glTF renderer.

References: https://mathproofs.blogspot.com/2005/07/mapping-cube-to-sphere.html ; https://ogldev.org/www/tutorial46/tutorial46.html . TinyGLTF license is retained in gltfloader/tinygltf/LICENSE.

## Morph Lab visual update
Dark studio interface, grouped controls, FPS header, jade sculpture, slate tiled floor, brass accents, architectural trim, warm spotlight and cool directional light. The original SSAO debug modes and adjustable parameters are retained. The missing GltfLoader include is fixed. Visual output and Qt compilation still require local verification.

## Courtyard scene
Colored procedural GLB courtyard; regenerate with `python courtyard.py` (numpy, trimesh). Camera reset gives overview. Morphing sculpture remains in courtyard.
