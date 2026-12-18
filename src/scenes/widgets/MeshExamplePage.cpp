/*
 Copyright (c) 2026 ETIB Corporation

 Permission is hereby granted, free of charge, to any person obtaining a copy of
 this software and associated documentation files (the "Software"), to deal in
 the Software without restriction, including without limitation the rights to
 use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
 of the Software, and to permit persons to whom the Software is furnished to do
 so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in all
 copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 SOFTWARE.
 */

/**
 * @file
 * @brief The Mesh example page: the model with and without a texture, the
 * fit size, the builder options and the setters.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/mesh.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::Entities;
	using gallery::logger;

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

}	 // namespace app::scenes::widgets
