# ProgressIndicator

A `ProgressIndicator` is a bar or a ring that shows how far a task has got,
determinate or not. Use `LinearDeterminate` or `CircularDeterminate` when the
task has a measurable value, and the indeterminate variants when work is
running but its progress is unknown.

## Minimal example

```cpp
// src/scenes/widgets/ProgressIndicatorExamplePage.cpp (excerpt)
#include <guillaume/entities/progress_indicator.hpp>

// ...
Progress::Builder builder(registry, *row);
widgets.push_back(builder.makeProgressIndicator(
	row, Progress::Variant::LinearDeterminate, 0.6f));
widgets.push_back(builder.makeProgressIndicator(
	row, Progress::Variant::LinearIndeterminate, 0.0f));
widgets.push_back(builder.makeProgressIndicator(
	row, Progress::Variant::CircularDeterminate, 0.3f));
widgets.push_back(builder.makeProgressIndicator(
	row, Progress::Variant::CircularIndeterminate, 0.0f));
```

[`makeProgressIndicator()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/progress_indicator.hpp#L212)
takes the entity that owns the indicator, then the variant and the value:

| Argument | Meaning |
| --- | --- |
| `parent` | The entity the indicator is attached to, usually a row. |
| `variant` | One of the four `ProgressIndicator::Variant` values. |
| `value` | Progress in `[0, 1]`, used by the determinate variants. |

The builder takes the component registry and the entity registry of the
parent. It returns to its defaults after each call, so one builder can create
several indicators in a row. The arguments of `makeProgressIndicator()`
replace the variant and value set with `withVariant()` or `withValue()`, while
the dimensions set with `withWidth()` or `withSize()` are kept.
`ProgressIndicator::create(registry, config, variant, value)` builds the same
widget without registering it in an entity registry; the caller owns it.

### Variants

[`ProgressIndicator::Variant`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/progress_indicator.hpp#L61)
chooses the shape and whether the indicator shows a value:

| Variant | Shape | Behaviour |
| --- | --- | --- |
| `LinearDeterminate` (the default) | 4 dp thick bar, 200 dp long by default | Filled from its start up to the value. |
| `LinearIndeterminate` | The same bar | A segment 60% as long as the bar slides along it. |
| `CircularDeterminate` | 4 dp thick ring, 48 dp wide by default | An arc starting at the top covers the value. |
| `CircularIndeterminate` | The same ring | A quarter-turn arc rotates around it. |

The determinate variants use the value as a ratio from `0` (nothing done) to
`1` (complete). Values outside `[0, 1]` are clamped. The indeterminate variants
store the value but do not draw it: `LinearIndeterminate` built with `0.8` and
built with `0.0` look the same. The value given at creation is drawn as it is;
later changes to the value animate over 200 ms. The indeterminate fill loops
on its own with a 1.5 second cycle.

### Builder options

Each `with...()` method returns the builder, so they chain. The pose and the
two dimensions configure the next indicator built with
`makeProgressIndicator()` or `registerEntity(parent)`.

| Call | Effect | Default |
| --- | --- | --- |
| `withVariant(variant)` | The variant of the next indicator | `LinearDeterminate` |
| `withValue(value)` | The initial progress, clamped to `[0, 1]` | `0` |
| `withWidth(width)` | Length of the bar, in dp; ignored by the circular variants | `200` |
| `withSize(size)` | Diameter of the ring, in dp; ignored by the linear variants | `48` |
| `withPose(pose)` | Position and orientation of the top-left corner | a default pose |

`withWidth()` and `withSize()` are chosen at build time and cannot be changed
afterwards: `setSurfaceConfig()` does not resize an indicator. The dimension
that does not apply to the current variant is kept, so a later `setVariant()`
from a bar to a ring uses it.

## Methods

| Call | Effect |
| --- | --- |
| `setValue(value)` | Set the progress in `[0, 1]`, clamped. The drawn fill moves to the new value over 200 ms. |
| `getValue()` | The value last set, the target of a running transition. |
| `getDisplayedValue()` | The progress drawn at the moment; it catches up with `getValue()` after 200 ms. |
| `setVariant(variant)` | Replace the track and fill with those of another variant, keeping the value. Does nothing when the variant is unchanged. |
| `getVariant()` | The variant of the indicator. |
| `setIndicatorColor(color)` | Recolor the fill. The track keeps its theme color; without a call the fill uses the theme's primary color. |
| `getIndicatorColor()` | The current fill color. |
| `setVisible(visible)` | Show or hide the indicator with a 200 ms fade. A hidden indicator keeps its place in the layout. |
| `isVisible()` / `getOpacity()` | Whether the indicator is meant to be visible, and the opacity of the fade at the moment. |

The setters return the indicator, so they chain. `SurfaceBase::setColor()`
does not recolor the track or the fill, and `SurfaceBase::setSurfaceConfig()`
cannot resize the indicator: use `setIndicatorColor()` and choose the
dimensions in the builder.

## ProgressIndicator or LoadingIndicator?

Both animate while work is in progress, and the indeterminate variants look
similar to a [`LoadingIndicator`](loading-indicator.md). The difference is
what they express and how they are controlled:

| | `ProgressIndicator` | `LoadingIndicator` |
| --- | --- | --- |
| Measurable progress | Determinate variants draw a value in `[0, 1]`. | No value: only an endless loop. |
| Variants | Linear or circular, determinate or indeterminate. | `Circular` arc or `Linear` bar, always indeterminate. |
| Lifecycle | Created visible; call `setVisible()` to hide it. | Starts at once; `stop()` fades it out and `start()` resumes. |

Use `ProgressIndicator` when the task reports a value to show, or when you
need one widget type that switches between determinate and indeterminate as
the work changes. Use `LoadingIndicator` when there is no value to show and the
widget only needs to start and stop with the work. See the
[`LoadingIndicator` page](loading-indicator.md) for its calls.

## In-app example

- Scene: `ProgressIndicatorExamplePage` in
  [`src/scenes/widgets/ProgressIndicatorExamplePage.cpp`](../../src/scenes/widgets/ProgressIndicatorExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Feedback** ->
  **ProgressIndicator page**. The Feedback page shows the same four variants
  in its **Progress, Loading** row plus the **ProgressIndicator page** button.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=progress-indicator ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/ProgressIndicatorExamplePage.cpp
void ProgressIndicatorExamplePage::onEnter(void)
	{
		using Progress = entities::ProgressIndicator;
		using Button   = entities::Button;
		auto &registry = getComponentRegistry();

		beginPage("ProgressIndicator");

		// The four variants, as in the feedback page.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			gallery::Entities widgets;
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::LinearDeterminate, 0.6f));
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::LinearIndeterminate, 0.0f));
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::CircularDeterminate, 0.3f));
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::CircularIndeterminate, 0.0f));
			endRow(row, "Variant", widgets);
		}

		// The indeterminate variants ignore their value: these two loop
		// the same way as the ones built with 0.0 above.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			gallery::Entities widgets;
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::LinearIndeterminate, 0.8f));
			widgets.push_back(builder.makeProgressIndicator(
				row, Progress::Variant::CircularIndeterminate, 0.8f));
			endRow(row, "Indeterminate value 0.8", widgets);
		}

		// setValue() moves the fill to the new progress over 200 ms.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			auto progress = builder.makeProgressIndicator(
				row, Progress::Variant::LinearDeterminate, 0.0f);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { progress };

			auto values = std::make_shared<std::vector<float>>(
				std::vector<float> { 0.25f, 0.5f, 0.75f, 1.0f, 0.0f });
			auto valueIndex = std::make_shared<std::size_t>(0);
			widgets.push_back(buttonBuilder.makeButton(
				row, "Next value",
				[progress, values, valueIndex]() {
					const float value = (*values)[*valueIndex];
					*valueIndex		  = (*valueIndex + 1) % values->size();
					progress->setValue(value);
					gallery::logger(
						"Progress value: "
						+ std::to_string(static_cast<int>(value * 100.0f))
						+ "%")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setValue", widgets);
		}

		// withWidth() sets the length of a bar and withSize() the
		// diameter of a ring. Both are chosen before the widget is built.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			gallery::Entities widgets;
			widgets.push_back(builder.withWidth(320.0f).makeProgressIndicator(
				row, Progress::Variant::LinearDeterminate, 0.7f));
			widgets.push_back(builder.withSize(64.0f).makeProgressIndicator(
				row, Progress::Variant::CircularDeterminate, 0.7f));
			endRow(row, "withWidth, withSize", widgets);
		}

		// setIndicatorColor() recolors the fill; setVisible() fades the
		// indicator out and in over 200 ms.
		{
			auto row = beginRow();
			Progress::Builder builder(registry, *row);
			auto progress = builder.makeProgressIndicator(
				row, Progress::Variant::CircularDeterminate, 0.6f);
			Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { progress };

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
				[progress, palettes, paletteIndex]() {
					*paletteIndex = (*paletteIndex + 1) % palettes->size();
					const auto &palette = (*palettes)[*paletteIndex];
					progress->setIndicatorColor(gallery::color(palette.role));
					gallery::logger(std::string("Progress color: ")
									+ palette.name)();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			widgets.push_back(buttonBuilder.makeButton(
				row, "Toggle visible",
				[progress]() {
					const bool visible = !progress->isVisible();
					progress->setVisible(visible);
					gallery::logger(std::string("Progress visible: ")
									+ (visible ? "true" : "false"))();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false));

			endRow(row, "setIndicatorColor, setVisible", widgets);
		}

		endPageWithBack("Feedback page", [this]() {
			goToScene<gallery::FeedbackPage>();
		});
	}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Next value` | `[gallery] Progress value: 25%`, then `50%`, `75%`, `100%` and `0%` | The fill moves to the new value over 200 ms. |
| `Next color` | `[gallery] Progress color: Secondary`, then `Tertiary`, `Error` and `Primary` | The fill changes color; the track keeps its theme color. The indicator starts with the theme's primary color. |
| `Toggle visible` | `[gallery] Progress visible: false`, then `true` | The indicator fades out and in over 200 ms and keeps its place in the row while hidden. |
| `Feedback page` | nothing | Returns to the family page; `Home` returns to the start-up scene. |

The static rows show the four variants, the indeterminate value being
ignored, and the builder dimensions: the **Variant** row builds one of each
variant, **Indeterminate value 0.8** shows two loops built with `0.8`, and
**withWidth, withSize** shows a 320 dp bar and a 64 dp ring at `0.7`.

## See also

- [guillaume `progress_indicator.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/progress_indicator.hpp):
  the widget, the builder and the setters.
- [guillaume `components/progress_indicator.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/progress_indicator.hpp):
  `Variant` and the state of the indicator.
- [guillaume `systems/progress_indicator.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/progress_indicator.hpp):
  sizing and drawing of the track and fill.
- [`LoadingIndicator` page](loading-indicator.md)
- Family page: [`FeedbackPage`](../../src/scenes/gallery/FeedbackPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)
