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
 * @brief The Surface example page: the elevation levels, the two modes and
 * the setters that restyle a surface at run time.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <array>
#include <cstddef>
#include <string>

#include <guillaume/theme.hpp>

#include <guillaume/components/layout.hpp>
#include <guillaume/entities/button.hpp>
#include <guillaume/entities/surface.hpp>
#include <guillaume/entities/text.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;
	namespace theme	   = guillaume::theme;

	using Surface = entities::Surface;

	using gallery::color;
	using gallery::Entities;
	using gallery::logger;
	using guillaume::SchemeColorRole;

	namespace
	{
		/// The elevation levels, from flat to highest.
		constexpr std::array<theme::ElevationLevel, 6> levels {
			theme::ElevationLevel::Level0, theme::ElevationLevel::Level1,
			theme::ElevationLevel::Level2, theme::ElevationLevel::Level3,
			theme::ElevationLevel::Level4, theme::ElevationLevel::Level5,
		};

		/**
		 * @brief Name of an elevation level, as printed by the controls.
		 * @param level The level.
		 * @return Its name, such as "Level3".
		 */
		const char *elevationName(theme::ElevationLevel level)
		{
			switch (level) {
				case theme::ElevationLevel::Level0:
					return "Level0";
				case theme::ElevationLevel::Level1:
					return "Level1";
				case theme::ElevationLevel::Level2:
					return "Level2";
				case theme::ElevationLevel::Level3:
					return "Level3";
				case theme::ElevationLevel::Level4:
					return "Level4";
				case theme::ElevationLevel::Level5:
					return "Level5";
				case theme::ElevationLevel::Count:
					break;
			}
			return "Level0";
		}
	}	 // namespace

	void SurfaceExamplePage::onEnter(void)
	{
		auto &registry = getComponentRegistry();

		_level		= 3;
		_isElevated = true;

		beginPage("Surface");

		// Level0 to Level5, all elevated: the fill and the shadow grow with
		// the level.
		{
			auto row = beginRow();
			Surface::Builder builder(registry, *row);
			Entities widgets;
			for (const auto level: levels) {
				auto surface = builder.withShape(theme::ShapeRole::Medium)
								   .makeSurface(row, level);
				surface->setSurfaceConfig(surface->getSurfaceConfig()
											  .setFixedWidth(72.0f)
											  .setFixedHeight(48.0f));
				widgets.push_back(surface);
			}
			endRow(row, "Elevation levels", widgets);
		}

		// The same level in both modes: Flat keeps the tint and drops the
		// shadow, Elevated keeps both.
		{
			auto row = beginRow();
			Surface::Builder builder(registry, *row);
			Entities widgets;
			for (const auto mode:
				 { Surface::Mode::Flat, Surface::Mode::Elevated }) {
				auto surface =
					builder.withShape(theme::ShapeRole::Medium)
						.makeSurface(row, theme::ElevationLevel::Level3, mode);
				surface->setSurfaceConfig(surface->getSurfaceConfig()
											  .setFixedWidth(72.0f)
											  .setFixedHeight(48.0f));
				widgets.push_back(surface);
			}
			endRow(row, "Flat and elevated", widgets);
		}

		// with...() builds the same panel as makeSurface(): a fixed size, a
		// padding, a spacing and a column, with the two texts laid out in
		// it.
		{
			auto row = beginRow();
			Surface::Builder builder(registry, *row);
			_interactive =
				builder.withElevation(theme::ElevationLevel::Level3)
					.withMode(Surface::Mode::Elevated)
					.withConfig(
						entities::SurfaceConfig()
							.setAxis(
								guillaume::components::Layout::Axis::Vertical)
							.setSpacing(8.0f)
							.setPadding(16.0f)
							.setFixedWidth(200.0f)
							.setFixedHeight(96.0f))
					.withShape(theme::ShapeRole::Large)
					.registerEntity(row);

			entities::Text::Builder textBuilder(registry, *_interactive);
			_interactive->setChildren({
				textBuilder.makeText(_interactive, "Surface",
									 theme::TypeRole::TitleMedium,
									 color(SchemeColorRole::OnSurface)),
				textBuilder.makeText(_interactive, "Grouped widgets",
									 theme::TypeRole::BodySmall,
									 color(SchemeColorRole::OnSurfaceVariant)),
			});
			endRow(row, "withConfig", { _interactive });
		}

		// setElevation() and setMode() restyle the panel above and print
		// what they applied.
		{
			auto row = beginRow();
			entities::Button::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.makeButton(
				row, "Elevation",
				[this]() {
					_level			 = (_level + 1) % levels.size();
					const auto level = levels[_level];
					_interactive->setElevation(level);
					logger(std::string("Surface elevation: ")
						   + elevationName(level))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Mode",
				[this]() {
					_isElevated = !_isElevated;
					_interactive->setMode(_isElevated ? Surface::Mode::Elevated
													  : Surface::Mode::Flat);
					logger(_isElevated ? "Surface mode: elevated"
									   : "Surface mode: flat")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "Controls", widgets);
		}

		endPageWithBack("Containers", [this]() {
			goToScene<gallery::ContainersPage>();
		});
	}

	void SurfaceExamplePage::onExit(void)
	{
		gallery::Page::onExit();
		_interactive.reset();
	}

}	 // namespace app::scenes::widgets
