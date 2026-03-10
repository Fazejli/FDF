# 🏔️ FdF — Wireframe 3D Terrain Renderer

> Isometric 3D terrain visualizer in C using MiniLibX.

![Score](https://img.shields.io/badge/Score-100%2F100-brightgreen?style=flat-square)
![Language](https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white)
![School](https://img.shields.io/badge/School-42-000000?style=flat-square)

---

## 📌 Overview

`FdF` (Fil de Fer — French for wireframe) reads a map file representing altitude values and renders it as a 3D wireframe using isometric projection.

---

## ✅ Features

- Parse `.fdf` map files with altitude values
- Isometric 3D projection
- Bresenham's line drawing algorithm
- Keyboard controls — rotate, zoom, translate
- Color gradient based on altitude

---

## 🚀 Usage

```bash
git clone https://github.com/Fazejli/fdf.git
cd fdf
make
./fdf maps/42.fdf
```

---

## 🧠 Key Concepts

- 3D-to-2D coordinate projection (isometric)
- Bresenham's line algorithm
- Matrix transformations (rotation, translation, scaling)
- MiniLibX graphics & event handling
- Parsing structured data files
