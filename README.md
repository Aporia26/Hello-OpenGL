# MY OPENGL PRACTICE
# 🌌 Hello, OpenGL!

A step-by-step progression of graphics pipeline milestones, documenting my journey into low-level rendering context execution, custom GLSL shader compilation, and coordinate texture mapping.

> ⚠️ **Note on Compiling:** This repository uses localized absolute directory paths for asset parsing and graphics dependencies. To build this on your local environment, ensure your `.vscode/tasks.json` and asset paths match your system setup.


---

## 🗺️ Learning Roadmap & Visual Milestones

Every file inside the `src/` directory represents a fully isolated and functional graphic rendering stage, linked to its corresponding GPU output viewport:

*   **`Window_GLFW.cpp`**
    *   *Technical Focus:* Initializing the GLFW environment, configuring viewport dimensions, managing Glad graphics context pointers, and constructing the fundamental event-polling render loop.
    *   *Output Output Preview:* *(Spins up a clean, responsive double-buffered empty window frame).*

*   **`Triangle_Shader.cpp`**
    *   *Technical Focus:* Stepping into the GPU pipeline. Generating Vertex Buffer Objects (VBO), configuring Vertex Array Objects (VAO), and executing hardcoded vertex/fragment shader pipelines.
    *   *Render Output:*
        <br><img src="images/Triangle.png" width="50%" alt="OpenGL Triangle Render" /><br>

*   **`EBO.cpp`**
    *   *Technical Focus:* Optimizing index configurations by implementing Element Buffer Objects (EBO) to render a quad cleanly while reducing vertex memory redundancies.
    *   *Render Output:*
        <br><img src="images/EBO.png" width="50%" alt="OpenGL EBO Quad Render" /><br>

*   **`More_Shaders.cpp`**
    *   *Technical Focus:* Experimenting with vertex attributes, passing dynamic color data down the graphics pipeline, and playing with custom fragment shader math.
    *   *Render Output:*
         <br><img src="images/Night_Walker.gif" alt="Rotation" width="60%" /><br>

*   **`shader.h`**
    *   *Technical Focus:* A custom header class blueprint built to automate reading, compiling, and linking GLSL shader source code files smoothly.

*   **`Textures.cpp`**
    *   *Technical Focus:* Experimenting with Texture generation, passing dynamic color data down the graphics pipeline, and playing with custom fragment shader math, and stb_image.h.
    *   *Render Output:*
        <br><img src="images/doorTexture.png" width="50%" alt="OpenGL Texture Render" /><br>
        <br><img src="images/doorTextureRGB.png" width="50%" alt="OpenGL Texture with funky Render" /><br>
        <br><img src="images/doubleTexture.png" width="50%" alt="OpenGL double Texture Render" /><br>
        
*   **`Transformation.cpp`**
    *   *Technical Focus:* Applying the vectors and matrix calculations and math with glm to get transformation on the rendered shape, understanding glm.
    *  *Render Output:*
       <br><img src="images/rotatingFace.gif" alt="Rotation" width="60%" /><br>

*   **`Coordinate_sys.cpp`**
    *   *Technical Focus:* Understood different coordinates spaces like local,world,view,clip ect, there significanceand conversion, and how projections works..
    *  *Render Output:*
       
       <br><img src="images/Perspective.png" alt="Rotation" width="40%" /><br>
       <img src="images/3D_cubeRender.gif" alt="Rotation" width="40%" />
      <br><img src="images/Z-buffer.gif" alt="Rotation" width="40%" /><br>
      <img src="images/Manycubes.png" alt="Rotation" width="50%" />

*   **`Fly_Camera.cpp`**
    *   *Technical Focus:* understanding camera vectors, how the LookAt matrix works, GLFW mouse inputs and how to capture the mouse and tracking. Also, understood view matrices in more depth.
    *   *Output Output Preview:* *(shows a smooth mouse track and wasd movement flying in the 3d environment).*

*   **`Lighting.cpp`**
    *   *Technical Focus:* Understanding how color works and the mathematics behind simulating lights. The phong model of lighting etc.
    *   *Output Output Preview:* *(shows a smooth lighting render).*

      <br><img src="images/ColorLight.gif" alt="Rotation" width="60%" /><br>
      
*   **`Material.cpp`**
    *   *Technical Focus:* understanding about different types of materials interacts with light differently causing difference in shininess and hence their                appearance and I have implemented it to 6 materials - Emerald, Gold, Silver and Cyan Plastic, Rubber, Chrome.
    *   *Output Output Preview:* *(Different materials).*
          <img src="images/Material.png" alt="Wow" width="50%" />
          
*   **`LightMaps.cpp`**
    *   *Technical Focus:* Learnt How to UV map texture images and project on to my cube. How we can use Diffusion, Specular and Emissive Light Maps textures onto          our mesh to get realistic lighting interaction with our mesh. 
    *   *Output Output Preview:* *(shows lightmap interaction).*

      <br><img src="images/LightMaps.gif" alt="texture maps" width="60%" /><br>

*   **`LightCasters.cpp`**
    *   *Technical Focus:* Learnt About three different light casters ie, directional(when source at infinity), point(for bulbs and all) and spotlight(for flash),
       understood the math behind, attenuation and smoothing edge cutoff. 
    *   *Output Output Preview:* *(shows light interaction).*
   <p align="center">
  <img src="images/directional.png" width="32%" alt="Directional Light" />
  <img src="images/point.png" width="32%" alt="Point Light" />
  <img src="images/spotlight.png" width="32%" alt="Spotlight" />
</p>
   * Also some Light Cookie Texture projection!
   <br/><img src="images/lightcookie.png" alt="texture projection with light" width="60%" /><br/>

 *   **`ModelLoading.cpp`**
    *   *Technical Focus:* Understood about obj wavefront, how it stores data into its format. Made Mesh and Model classes where Model class loads the asset via Assimp and the Mesh class takes its data passed from Model class. Loaded the implementation on .GLB file loading Custom-Made Model.
    *   *Output Output Preview:* *(shows CUSTOM-Asset).*
     <br/>
   <p align="center">
  <img src="images/Rifle.png" width="32%" alt="Directional Light" />
  <img src="images/Rifle_wireframe.png" width="32%" alt="Point Light" />
  <img src="images/Rifle_Lit.png" width="32%" alt="Spotlight" />
</p>

*   **`Depth & Stencil Buffer.cpp`**
    *   *Technical Focus:* What Depth buffer stores and how to make them precise and, visualizing depth buffers in a scene. Also, how to Prevent Z-Fighting.
      And, how we can manipulate Stencil as Masks on pixels, some implementation done are, outlining/highlighting, X-ray like Wallhack, and real time shadows and reflections using shadow volume etc.
   *   *Output Output Preview:* *(shows Cool Effects).*
     <br/>
      <img src="images/Depth1.png" width="32%" alt="Directional Light" />
     <img src="images/Depth2.png" width="32%" alt="Point Light" />
      <img src="images/outline_stencil1.png" width="32%" alt="Point Light" />
       <img src="images/outline_stencil2.png" width="32%" alt="Point Light" />
       <img src="images/outline_stencil3.png" width="32%" alt="Point Light" />

*   **`Blending.cpp`**

  
---

## 🛠️ Environment & Toolkit
- **Language Architecture:** C++ (ISO Standard)
- **Graphics API:** OpenGL (Core Profile Layout)
- **Context Handling:** GLFW 3 + GLAD

---
*Documenting my computer graphics and low-level pipeline foundations during Semester 1 of B.Tech CSE.*
