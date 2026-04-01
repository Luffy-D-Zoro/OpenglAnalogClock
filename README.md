# 🕒 Real-Time Analog Clock using OpenGL (C++)

A real-time **analog clock visualization** built using **OpenGL**, **GLFW**, and **GLAD** in C++.
This project renders a textured clock face and dynamically updates hour, minute, and second hands based on system time.

---

## 📌 Features

* 🕒 Real-time clock using system time
* 🎨 Textured clock background
* 📐 Smooth circular geometry using trigonometry
* ⏱️ Accurate hour, minute, and second hand movement
* ⚡ GPU rendering using OpenGL shaders
* 🧠 Dynamic vertex updates for animation

---

## 🧱 Tech Stack

* Language: **C++**
* Graphics: **OpenGL (Core Profile 3.3)**
* Windowing: **GLFW**
* Loader: **GLAD**
* Image Loading: **stb_image**

---

## 📁 How It Works

1. Generates circular geometry using sine and cosine
2. Loads a texture for the clock face
3. Uses vertex and fragment shaders for rendering
4. Fetches system time (`time.h`)
5. Converts time into angles:

   * Seconds → 6° per tick
   * Minutes → 6° per tick + smooth seconds adjustment
   * Hours → 30° per tick + minute/second adjustment
6. Dynamically updates hand positions every frame
7. Renders using OpenGL primitives

---

## ▶️ How to Run

### 🔧 Requirements

* C++ Compiler (GCC / MinGW / MSVC)
* OpenGL 3.3+
* GLFW
* GLAD

---

### 🛠️ Compile (Example using MinGW)

```bash id="c1k29d"
g++ main.cpp -lglfw3 -lopengl32 -lgdi32 -o clock
```

---

### ▶️ Run

```bash id="9x2lfa"
./clock
```

---

## 📷 Output

* Displays a textured analog clock
* Hands move in real-time based on system clock

---

## 📐 Core Concepts Used

* Trigonometry (sin, cos for circular motion)
* Coordinate transformations
* Shader programming (GLSL)
* Texture mapping
* Real-time animation
* Aspect ratio correction

---

## ⚠️ Limitations

* Texture path is hardcoded (not portable)
* No dynamic window resizing handling for layout
* Limited visual styling (no anti-aliasing, shadows, etc.)
* No user interaction (pure visualization)
* Platform-dependent setup (OpenGL + GLFW configuration)

---

## 🚀 Future Improvements

* Load textures dynamically from relative paths
* Add smooth animations (interpolation)
* Improve UI/visual effects (anti-aliasing, shadows)
* Add digital time display
* Make it cross-platform friendly
* Add user customization (themes, colors)

---

## 🧠 What I Learned

* OpenGL rendering pipeline
* Shader programming basics
* Real-time graphics updates
* Coordinate systems and transformations
* Time-based animation logic
* Managing GPU buffers dynamically

---

## 🎯 Conclusion

This project demonstrates how mathematical concepts like trigonometry combine with GPU rendering to create real-time visual systems.
It serves as a strong foundation for learning computer graphics and interactive visual applications.

---

## 📜 License

MIT License
