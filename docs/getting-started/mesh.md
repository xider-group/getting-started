# Mesh

A `Mesh` is a 3D model loaded from a file and placed in the layout. Use it for
a product, a prop or any model that should sit in the page next to the other
widgets; a flat picture is an `Image`.

## What a Mesh is

[`Mesh`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/mesh.hpp)
is a leaf widget: it has no children, and it is not a separate scene or a
second camera. It lives in the same ECS scene as the view, the text and the
buttons around it, and the layout measures it as a box in the 2D page. Its
state is in
[`components::Mesh`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/mesh.hpp)
(the model path, the optional texture path and the fit size), plus the
entity's `Transform` and `Bound`.

The model is not rasterised by guillaume. The widget's `Bound` is measured
from the model's bounding box every frame, guillaume places and uploads the
model through its mesh renderable, and the engine - evan's Vulkan renderer in
this application, see [evan.md](../evan.md) - draws it.

## Creating a mesh

[`Mesh::Builder`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/mesh.hpp)
takes the component registry and the entity registry that owns the mesh (the
row or the view it is placed in). `makeMesh()` builds the mesh, registers it
under `parent` and resets the builder to its defaults:

```cpp
Mesh::Builder builder(registry, *row);
auto teapot = builder.makeMesh(row, "models/teapot.obj", "");
teapot->setFitSize(160.0f);
```

| `makeMesh()` argument | Meaning |
| --- | --- |
| `parent` | The entity the mesh is attached to, usually the row. |
| `meshPath` | The model file to draw, relative to the assets directory. |
| `texturePath` | The texture applied to the model, or an empty string for the default material. Empty is the default. |

An empty `texturePath` draws the model with the default material, flat and
untextured, which shows its silhouette on the page. Passing a texture path
applies that image to the model. The same fields can be set one at a time
with `withMeshPath(path)` and `withTexturePath(path)`, then built with
`registerEntity(parent)`; the "Builder options" row of the scene does this.
The builder returns to its defaults after each widget, so one builder can
build a row of models.

## Model and texture paths

Both paths are relative to the application's assets directory, as described
in [`assets/README.md`](../../assets/README.md): `models/teapot.obj` and
`textures/default_texture.png`. They are not stored in `assets/`: the build
copies them from the pinned libraries through
[`cmake/EngineAssets.cmake`](../../cmake/EngineAssets.cmake). A file placed
under `assets/` at the same path replaces the library's one.

A path that matches no file is not an error at build time. The mesh is then
not drawn: `MeasureMesh` logs `Failed to load model '<path>'` and `MeshRender`
logs `Failed to load model '<path>'` and removes the engine object. The
"Mesh path" button of the scene shows this by switching to
`models/missing.obj` and back.

## Fit size

Model files use arbitrary units, so a model can come out tiny or enormous on
the page. `setFitSize(size)` scales the model so its longest side is `size`
dp, while keeping the proportions of the file:

```cpp
teapot->setFitSize(160.0f);
```

Without a fit size, the model keeps the units of its file. `setFitSize()` is
the way to size a mesh in the layout: the entity's `Bound` is overwritten
every frame by
[`systems::MeasureMesh`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/measure_mesh.hpp)
with the measured box of the model, so writing the `Bound` yourself does not
resize or lay it out.

## Changing a mesh after creation

The setters return the mesh, so they chain, and the next Measure and Render
phases pick up the new value:

| Call | Effect |
| --- | --- |
| `setMeshPath(path)` | Changes the model file. |
| `setTexturePath(path)` | Changes the texture; an empty string returns to the flat default material. |
| `setFitSize(size)` | Changes the longest side in dp; `std::nullopt` returns to the file's units. |

## What draws it

The mesh render systems are guillaume's, but the drawing is the engine's:

- [`systems::MeasureMesh`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/measure_mesh.hpp)
  runs in the Measure phase, loads the model through the resource provider,
  caches its size and writes the scaled width and height into the entity's
  `Bound`.
- [`systems::MeshRender`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/mesh_render.hpp)
  runs in the Render phase, loads the model at the entity's pose with the
  optional texture, moves its vertices into the entity's box and wraps them in
  a [`guillaume::MeshRenderable`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/mesh_renderable.hpp)
  with the material `default_material` or `image_<texturePath>`. It uploads
  that renderable to the `utility::Engine`, which evan implements.

## Minimal example

This is an excerpt from `onEnter()` of the scene that this page documents,
copied from `src/scenes/widgets/MeshExamplePage.cpp`:

```cpp
// src/scenes/widgets/MeshExamplePage.cpp (excerpt)
using Mesh = entities::Mesh;	// at the top of onEnter()

auto row = beginRow();
Mesh::Builder builder(registry, *row);
auto teapot = builder.makeMesh(row, "models/teapot.obj", "");
teapot->setFitSize(160.0f);
endRow(row, "No texture", { teapot });
```

The scene builds a page with rows for the untextured model, the textured
model, two fit sizes, the builder options, and one model changed by buttons.
Each row calls `beginRow()`, creates the mesh with the row as its parent, and
passes it to `endRow()`, which puts the caption and the widget in the row.

## In-app example

- Scene: `MeshExamplePage` in
  [`src/scenes/widgets/MeshExamplePage.cpp`](../../src/scenes/widgets/MeshExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Mesh** -> **Mesh page**.
- By name: `GETTING_STARTED_WIDGET=mesh ./build/bin/getting_started`.
- Without a person closing the window:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=mesh ./build/bin/getting_started`.

The page shows the untextured teapot, the same teapot with
`textures/default_texture.png`, the teapot at fit sizes 80 dp and 200 dp, the
builder options, and one model changed by three buttons. Each click prints a
`[gallery]` line:

| Click | What it prints | What changes on screen |
| --- | --- | --- |
| **Texture** | `mesh texture: textures/default_texture.png`, then `mesh texture: none` | The after-creation model switches between the textured and the flat default material. |
| **Fit size** | `mesh fit size: 80`, then `mesh fit size: 200` and `mesh fit size: 120` | The after-creation model is rescaled to that longest side in dp. |
| **Mesh path** | `mesh path: models/missing.obj`, then `mesh path: models/teapot.obj` | The after-creation model disappears while the path matches no file, with a `Failed to load model` warning, and comes back on the next click. |
| **Mesh page** | nothing | Returns to `MeshPage`; **Home** returns to `HomeScene`. |

This is the whole `onEnter()` of the scene:

```cpp
// src/scenes/widgets/MeshExamplePage.cpp
	void MeshExamplePage::onEnter(void)
	{
		using Mesh	   = entities::Mesh;
		auto &registry = getComponentRegistry();

		beginPage("Mesh");

		// The smallest call: a model path and an empty texture. The engine
		// draws the model flat, showing its silhouette.
		{
			auto row = beginRow();
			Mesh::Builder builder(registry, *row);
			auto teapot = builder.makeMesh(row, "models/teapot.obj", "");
			teapot->setFitSize(160.0f);
			endRow(row, "No texture", { teapot });
		}

		// The same model with a texture applied.
		{
			auto row = beginRow();
			Mesh::Builder builder(registry, *row);
			auto teapot = builder.makeMesh(row, "models/teapot.obj",
										   "textures/default_texture.png");
			teapot->setFitSize(160.0f);
			endRow(row, "Texture", { teapot });
		}

		// setFitSize() scales the longest side; without it the model keeps
		// the units of its file.
		{
			auto row = beginRow();
			Mesh::Builder builder(registry, *row);
			auto small = builder.makeMesh(row, "models/teapot.obj", "");
			small->setFitSize(80.0f);
			auto large = builder.makeMesh(row, "models/teapot.obj", "");
			large->setFitSize(200.0f);
			endRow(row, "Fit size", { small, large });
		}

		// with...() configures the same fields as makeMesh(), then
		// registerEntity() builds and registers the widget.
		{
			auto row = beginRow();
			Mesh::Builder builder(registry, *row);
			auto teapot = builder.withMeshPath("models/teapot.obj")
							  .withTexturePath("textures/default_texture.png")
							  .registerEntity(row);
			teapot->setFitSize(120.0f);
			endRow(row, "Builder options", { teapot });
		}

		// One model changed by the buttons: setTexturePath(), setFitSize()
		// and setMeshPath(). Each click prints what changed.
		{
			auto row = beginRow();
			Mesh::Builder builder(registry, *row);
			auto sample = builder.makeMesh(row, "models/teapot.obj", "");
			sample->setFitSize(120.0f);

			entities::Button::Builder buttonBuilder(registry, *row);
			Entities widgets { sample };

			auto textured = std::make_shared<bool>(false);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Texture",
				[sample, textured]() {
					const bool useTexture = !*textured;
					*textured			  = useTexture;
					sample->setTexturePath(
						useTexture ? "textures/default_texture.png" : "");
					logger(useTexture
							   ? "mesh texture: textures/default_texture.png"
							   : "mesh texture: none")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));

			auto fitSizes = std::make_shared<std::vector<float>>(
				std::vector<float> { 120.0f, 80.0f, 200.0f });
			auto fitIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Fit size",
				[sample, fitSizes, fitIndex]() {
					*fitIndex		 = (*fitIndex + 1) % fitSizes->size();
					const float size = (*fitSizes)[*fitIndex];
					sample->setFitSize(size);
					logger("mesh fit size: "
						   + std::to_string(static_cast<int>(size)))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));

			auto missing = std::make_shared<bool>(false);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Mesh path",
				[sample, missing]() {
					*missing = !*missing;
					const char *path =
						*missing ? "models/missing.obj" : "models/teapot.obj";
					sample->setMeshPath(path);
					logger(std::string("mesh path: ") + path)();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));

			endRow(row, "After creation", widgets);
		}

		endPageWithBack("Mesh page", [this]() {
			goToScene<gallery::MeshPage>();
		});
	}

```

## See also

- [guillaume `mesh.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/mesh.hpp)
- [guillaume `components/mesh.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/mesh.hpp)
- [guillaume `systems/measure_mesh.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/measure_mesh.hpp)
- [guillaume `systems/mesh_render.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/mesh_render.hpp)
- Family page: [`MeshPage`](../../src/scenes/gallery/MeshPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)
