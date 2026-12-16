# LoadingIndicator

A `LoadingIndicator` is a looping animation shown while work is in progress: a
rotating arc (`Circular`) or a sliding bar (`Linear`). It shows no value; it
starts with the work and stops when the work is done. Use a
[`ProgressIndicator`](progress-indicator.md) when the task reports a value or
when one widget must switch between determinate and indeterminate.

## Minimal example

```cpp
// src/scenes/widgets/LoadingIndicatorExamplePage.cpp (excerpt)
#include <guillaume/entities/loading_indicator.hpp>

// ...
Loading::Builder builder(registry, *row);
widgets.push_back(
	builder.makeLoadingIndicator(row, Loading::Variant::Circular));
widgets.push_back(
	builder.makeLoadingIndicator(row, Loading::Variant::Linear));
```

[`makeLoadingIndicator()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L175)
takes the entity that owns the indicator, then the variant:

| Argument | Meaning |
| --- | --- |
| `parent` | The entity the indicator is attached to, usually a row. |
| `variant` | `LoadingIndicator::Variant::Circular` or `Linear`. |

The builder takes the component registry and the entity registry of the parent.
It returns to its defaults after each call, so one builder can create several
indicators in a row. The variant argument replaces one set with `withVariant()`;
the pose and size are kept. `LoadingIndicator::create(registry, config, variant)`
builds the same widget without registering it in an entity registry; the caller
owns it. For the `Circular` variant, a fixed height in `config` is taken as the
diameter.

### Variants

[`LoadingIndicator::Variant`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/loading_indicator.hpp#L60)
chooses the shape:

| Variant | Shape | Default geometry |
| --- | --- | --- |
| `Circular` (the default) | A three-quarter-turn arc rotating around a circle. | A square whose side is the size, 48 dp by default; the stroke is one twelfth of the side (4 dp at 48 dp). |
| `Linear` | A bar sliding along a track. | A 200 dp long, 4 dp thick track with an 80 dp bar; `setSize()` does not change it. |

An indicator is a `SurfaceBase` whose shape is owned by
`systems::LoadingIndicator`: every frame the system writes a fixed size, zero
padding and spacing, the corner radius and a transparent container. That is the
indicator's contract, not a style, because a visible container would hide the
arc or the bar. `SurfaceBase::setSurfaceConfig()` does not resize it and
`SurfaceBase::setColor()` does not recolor the arc or the bar: use `setSize()`
and `setIndicatorColor()` instead.

The looping animation of the arc or the bar has a 1.5 second cycle
(`theme::MotionScale::IndeterminateCycle`).

## LoadingIndicator or ProgressIndicator?

Both animate while work is in progress, and an indeterminate
[`ProgressIndicator`](progress-indicator.md) looks similar. The difference is
what they express and how they are controlled:

| | `LoadingIndicator` | `ProgressIndicator` |
| --- | --- | --- |
| Value | None: the animation only loops. | The determinate variants draw a value in `[0, 1]`. |
| Variants | `Circular` or `Linear`, always indeterminate. | Linear or circular, determinate or indeterminate. |
| Lifecycle | Starts at once; `stop()` fades it out and `start()` resumes it. | Created visible; `setVisible()` hides and shows it. |
| Builder | `makeLoadingIndicator(parent, variant)`. | `makeProgressIndicator(parent, variant, value)`. |

Use `LoadingIndicator` when there is no value to show and the widget only needs
to start and stop with the work. See the
[`ProgressIndicator` page](progress-indicator.md) when the task reports
progress.

## Builder options

Each `with...()` method returns the builder, so they chain, and
`registerEntity(parent)` builds and attaches the indicator. They configure the
next indicator built, whether with `registerEntity()` or with
`makeLoadingIndicator()`.

| Call | Effect | Default |
| --- | --- | --- |
| [`withVariant(variant)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L153) | `Circular` or `Linear` | `Circular` |
| [`withSize(size)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L162) | Diameter of the `Circular` variant, in dp; throws `std::invalid_argument` when not positive. `Linear` ignores it but keeps it for a later switch to `Circular`. | `48` |
| [`withPose(pose)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L146) | Position and orientation of the top-left corner before layout. | a default pose |

Inside a row the layout system writes the position of each child, so the pose
set with `withPose()` is replaced by the row's layout.

## Lifecycle and setters

A new indicator is already running: the looping animation of the arc or the bar
starts at creation. `stop()` stops the loop and fades the indicator out over
200 ms (`theme::MotionDuration::Short4`); `start()` resumes the loop and fades
it back in over 200 ms. `isRunning()` reports whether the loop is playing.

`setHidesWhenStopped()` decides what a stopped indicator looks like:

- `true` (the default): `stop()` fades it out to invisible. It keeps its place
  in its parent's layout.
- `false`: a stopped indicator stays drawn, frozen in place, at opacity 1.

The setting takes effect at once: changing it on a stopped indicator fades it
out or back in over 200 ms.

The setters return the indicator, so they chain:

| Call | Effect |
| --- | --- |
| [`start()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L232) | Start (or resume) the looping animation and fade the indicator in over 200 ms. |
| [`stop()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L242) | Stop the loop. The indicator fades out over 200 ms unless `setHidesWhenStopped(false)` was called. |
| [`isRunning()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L249) | `true` between `start()` and `stop()`; `true` for a new indicator. |
| [`setHidesWhenStopped(hides)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L261) / `hidesWhenStopped()` | Choose or read whether a stopped indicator is hidden; takes effect at once. |
| [`setSize(size)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L303) / `getSize()` | Change or read the diameter of the `Circular` variant, in dp; must be positive or throws `std::invalid_argument`. Rebuilds the arc and redraws at once. `Linear` ignores it but stores it for a later switch to `Circular`. |
| `getStrokeWidth()` | Thickness of the arc in dp: the diameter divided by 12. |
| [`setIndicatorColor(color)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L283) / `getIndicatorColor()` | Override or read the color of the arc or bar; redraws at once. Without an override it uses the theme's `Primary` color. |
| [`setVariant(variant)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp#L217) / `getVariant()` | Change or read the variant. Does nothing when the variant is unchanged; otherwise replaces the arc or the bar. |
| `getOpacity()` | Opacity of the fade at the moment, 0 (hidden) to 1 (fully drawn). |

## In-app example

- Scene: `LoadingIndicatorExamplePage` in
  [`src/scenes/widgets/LoadingIndicatorExamplePage.cpp`](../../src/scenes/widgets/LoadingIndicatorExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Feedback** ->
  **LoadingIndicator page**. The Feedback page shows both variants in its
  **Progress, Loading** row plus the **LoadingIndicator page** button.
- By name:
  `GETTING_STARTED_WIDGET=loading-indicator ./build/bin/getting_started`.
  To check the page without a person closing the window:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=loading-indicator ./build/bin/getting_started`.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/LoadingIndicatorExamplePage.cpp
	void LoadingIndicatorExamplePage::onEnter(void)
	{
		using Loading  = entities::LoadingIndicator;
		using Button   = entities::Button;
		auto &registry = getComponentRegistry();

		beginPage("LoadingIndicator");

		// Both variants, as in the feedback page. They start animating as
		// soon as they are created.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(
				builder.makeLoadingIndicator(row, Loading::Variant::Circular));
			widgets.push_back(
				builder.makeLoadingIndicator(row, Loading::Variant::Linear));
			endRow(row, "Variant", widgets);
		}

		// withPose(), withVariant() and withSize() configure the next
		// indicator built with registerEntity(). Inside a row the layout
		// writes the position, so the pose is replaced.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.withVariant(Loading::Variant::Circular)
								  .withSize(64.0f)
								  .withPose(PoseF())
								  .registerEntity(row));
			widgets.push_back(builder.withVariant(Loading::Variant::Linear)
								  .withPose(PoseF())
								  .registerEntity(row));
			endRow(row, "withVariant, withSize, withPose", widgets);
		}

		// A new indicator is already running. stop() fades it out over
		// 200 ms and start() fades it back in; isRunning() reports which.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			auto loading =
				builder.makeLoadingIndicator(row, Loading::Variant::Circular);
			Button::Builder buttonBuilder(registry, *row);
			Entities widgets { loading };

			widgets.push_back(buttonBuilder.makeButton(
				row, "Start",
				[loading]() {
					loading->start();
					logger(std::string("Loading running: ")
						   + (loading->isRunning() ? "true" : "false"))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Stop",
				[loading]() {
					loading->stop();
					logger(std::string("Loading running: ")
						   + (loading->isRunning() ? "true" : "false"))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "start, stop", widgets);
		}

		// setSize() changes the diameter of a circular indicator (and its
		// stroke, one twelfth of the diameter). The linear variant ignores
		// it.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			auto loading =
				builder.makeLoadingIndicator(row, Loading::Variant::Circular);
			Button::Builder buttonBuilder(registry, *row);
			Entities widgets { loading };

			auto sizes = std::make_shared<std::vector<float>>(
				std::vector<float> { 24.0f, 32.0f, 48.0f, 64.0f });
			auto sizeIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next size",
				[loading, sizes, sizeIndex]() {
					const float size = (*sizes)[*sizeIndex];
					*sizeIndex		 = (*sizeIndex + 1) % sizes->size();
					loading->setSize(size);
					logger("Loading size: "
						   + std::to_string(static_cast<int>(size)))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setSize", widgets);
		}

		// setIndicatorColor() overrides the theme's Primary color of the
		// arc or the bar.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			auto loading =
				builder.makeLoadingIndicator(row, Loading::Variant::Circular);
			Button::Builder buttonBuilder(registry, *row);
			Entities widgets { loading };

			auto palettes =
				std::make_shared<std::vector<Palette>>(std::vector<Palette> {
					{ "Primary", SchemeColorRole::Primary },
					{ "Secondary", SchemeColorRole::Secondary },
					{ "Tertiary", SchemeColorRole::Tertiary },
					{ "Error", SchemeColorRole::Error },
				});
			auto paletteIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next color",
				[loading, palettes, paletteIndex]() {
					*paletteIndex = (*paletteIndex + 1) % palettes->size();
					const auto &palette = (*palettes)[*paletteIndex];
					loading->setIndicatorColor(color(palette.role));
					logger(std::string("Loading color: ") + palette.name)();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setIndicatorColor", widgets);
		}

		// setHidesWhenStopped() decides what a stopped indicator does. This
		// one is stopped and does not hide, so it stays visible and still;
		// toggling hides when stopped fades it out and back in.
		{
			auto row = beginRow();
			Loading::Builder builder(registry, *row);
			auto loading =
				builder.makeLoadingIndicator(row, Loading::Variant::Circular);
			loading->setHidesWhenStopped(false).stop();
			Button::Builder buttonBuilder(registry, *row);
			Entities widgets { loading };

			auto hides = std::make_shared<bool>(false);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Toggle hides",
				[loading, hides]() {
					*hides = !*hides;
					loading->setHidesWhenStopped(*hides);
					logger(std::string("Loading hides when stopped: ")
						   + (*hides ? "true" : "false"))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setHidesWhenStopped", widgets);
		}

		endPageWithBack("Feedback page", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Start` | `[gallery] Loading running: true` | The indicator fades back in over 200 ms and resumes its loop. |
| `Stop` | `[gallery] Loading running: false` | The loop stops and the indicator fades out over 200 ms, keeping its place in the row. |
| `Next size` | `[gallery] Loading size: 24`, then `32`, `48` and `64` | The circular indicator resizes and its stroke follows at one twelfth of the diameter. |
| `Next color` | `[gallery] Loading color: Secondary`, then `Tertiary`, `Error` and `Primary` | The arc changes color; it starts with the theme's `Primary` color. |
| `Toggle hides` | `[gallery] Loading hides when stopped: true`, then `false` | The stopped indicator fades out when `true` and fades back in, still, when `false`. |
| `Feedback page` | nothing | Returns to the family page; `Home` returns to the start-up scene. |

The static rows show the two variants and the builder options: **Variant**
builds a `Circular` and a `Linear` indicator as in the gallery, and
**withVariant, withSize, withPose** builds a 64 dp circular indicator and a
linear one through the `with...()` chain. The **setHidesWhenStopped** sample
starts stopped with hiding off, so it is visible and still until **Toggle
hides** turns hiding on.

## See also

- [guillaume `loading_indicator.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/loading_indicator.hpp):
  the widget, the builder and the setters.
- [guillaume `components/loading_indicator.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/loading_indicator.hpp):
  `Variant` and the state of the indicator.
- [guillaume `systems/loading_indicator.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/loading_indicator.hpp):
  sizing, drawing and the fade.
- [`ProgressIndicator` page](progress-indicator.md)
- Family page: [`FeedbackPage`](../../src/scenes/gallery/FeedbackPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)
