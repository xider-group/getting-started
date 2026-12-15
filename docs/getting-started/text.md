# Text

A `Text` is one run of characters drawn with a type role and a colour. It is
a leaf widget: it has no children and no interaction of its own. Use it for a
label, a title, a paragraph or any other static string; when the string
changes while the scene is shown, keep the `Text` and call `setContent()` on
it.

## Minimal example

```cpp
// src/scenes/widgets/TextExamplePage.cpp (excerpt)
using Text = entities::Text;
auto &registry = getComponentRegistry();

Text::Builder builder(registry, *row);
auto title = builder.makeText(
    row, "Headline", theme::TypeRole::HeadlineSmall,
    gallery::color(SchemeColorRole::OnSurface));
```

The builder takes the component registry and the entity registry of the
parent, and the same parent is the first argument of `makeText()`. In the
scene the parent is a row of the page (`beginRow()`); in an application scene
it is the view the text belongs to. The builder is back to its defaults after
each call, so one builder can create several texts in a row.

`makeText()` has two overloads:

| Call | What it sets |
| --- | --- |
| `makeText(parent, content, role, color)` | the type role, which gives the size, weight and line height |
| `makeText(parent, content, fontSize, color)` | an explicit size, in dp; the role stays `BodyMedium` and still gives the weight and line height |

Prefer the role overload. It follows the type scale of the active theme, so a
theme change updates the text. An explicit size only replaces the size of the
role; the weight and line height still come from that role.
A later call to `setTypeRole()` or `withTypeRole()` drops the explicit size.

`Text::create(registry, content, role, color)` builds the same widget without
registering it in an entity registry; the caller owns it. Use it only when a
widget must own a text it did not create through a builder.

## Type roles

`Role` is `guillaume::theme::TypeRole`. The sample builds one text for the
five roles it uses:

| Role | Size / line height | Weight |
| --- | --- | --- |
| `DisplaySmall` | 36 / 44 dp | regular |
| `HeadlineSmall` | 24 / 32 dp | regular |
| `TitleMedium` | 16 / 24 dp | medium |
| `BodyMedium` | 14 / 20 dp | regular |
| `LabelSmall` | 11 / 16 dp | medium |

The full list is `theme::TypeRole` in
[`theme/typescale.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/theme/typescale.hpp):
`Display`, `Headline`, `Title`, `Label` and `Body`, each in `Large`, `Medium`
and `Small`, plus `Default`. `Count` is not a role. The token of a role is a
`TypeToken` (font family, weight, size, line height and letter spacing), so
the theme can change what a role looks like without changing the scene.

There is no font-type enum on `Text`. An older revision had a `Text::Type`
enum (`Normal`, `Condensed`, `Monospace`, `Serif`, `Slab`) that no system
read; it was removed. Since `v2026.9.0` the systems do read the font family
and weight of the role: `theme::fontPath(family, weight)` resolves
`fonts/<Family>/<Family>-<Weight>.ttf`, the library ships the upright Roboto
family (Thin 100 to Black 900, no italic), and an unknown family falls back
to Roboto with one warning per name. A different family needs its directory
under the resource root and its entry in the library's bundled families.

## Colour

The colour argument is a `utility::graphic::Color32Bit`, not a role. Resolve a
`guillaume::SchemeColorRole` with `guillaume::getActiveColor(role)`; the
gallery wraps that call in `gallery::color(role)`:

```cpp
auto secondary = builder.makeText(
    row, "OnSurfaceVariant", theme::TypeRole::BodyMedium,
    gallery::color(SchemeColorRole::OnSurfaceVariant));
auto error = builder.makeText(
    row, "Error", theme::TypeRole::BodyMedium,
    gallery::color(SchemeColorRole::Error));
```

`OnSurface` is the regular text colour, `OnSurfaceVariant` the quieter one,
`Primary` an accent and `Error` a failure. The full list is
`guillaume::SchemeColorRole` in
[`theme.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/theme.hpp).

The colour is resolved when the text is built and stored as a value:
changing the active theme does not recolour an existing text. To follow a
live theme change, call `setColor(guillaume::getActiveColor(role))` again, or
rebuild the scene.

## Changing a text after creation

| Call | Effect |
| --- | --- |
| `setContent(content)` | replaces the characters; the bound is measured at the next Measure phase |
| `setTypeRole(role)` | sets the role and drops any explicit font size; resolves the metrics at once |
| `setFontSize(size)` | overrides the size of the role, in dp; the weight and line height still come from the role |
| `setColor(color)` | replaces the colour |
| `getTypeRole()` | returns the current role |

The setters return the text, so they chain. `setContent()` is what
[`HomeScene`](../../src/scenes/HomeScene.cpp) uses for its status line: the
host loop writes a new string into the text it kept when it built the page.
Changing a text from code does not call an interaction handler, and the
update runs inside the frame like any other widget call.

## Builder options

Every `with...` method returns the builder, so they chain, and
`registerEntity(parent)` builds and attaches the text.

| Call | Effect | Default |
| --- | --- | --- |
| `withContent(content)` | the characters to draw | empty |
| `withTypeRole(role)` | the type role; drops an explicit size | `BodyMedium` |
| `withFontSize(size)` | an explicit size in dp, overriding the role size | the role size |
| `withColor(color)` | the colour | the `OnSurface` colour of the theme when the builder was reset |
| `registerEntity(parent)` | builds the text and attaches it to `parent` | — |

Call `withTypeRole()` before `withFontSize()`: the role setter drops the
size.

## In-app example

- Scene: `TextExamplePage` in
  `src/scenes/widgets/TextExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Text and input** ->
  **Text page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=text ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/TextExamplePage.cpp
void TextExamplePage::onEnter(void)
{
    using Text = entities::Text;
    auto &registry = getComponentRegistry();

    beginPage("Text");

    // One text per role of the type scale used by the sample. The role
    // gives the size, weight and line height.
    {
        auto row = beginRow();
        Text::Builder builder(registry, *row);
        gallery::Entities widgets;
        const std::vector<std::pair<std::string, theme::TypeRole>> roles {
            { "Display", theme::TypeRole::DisplaySmall },
            { "Headline", theme::TypeRole::HeadlineSmall },
            { "Title", theme::TypeRole::TitleMedium },
            { "Body", theme::TypeRole::BodyMedium },
            { "Label", theme::TypeRole::LabelSmall },
        };
        for (const auto &[label, role]: roles) {
            widgets.push_back(builder.makeText(
                row, label, role,
                gallery::color(SchemeColorRole::OnSurface)));
        }
        endRow(row, "Type role", widgets);
    }

    // The same role drawn with several colours of the scheme.
    {
        auto row = beginRow();
        Text::Builder builder(registry, *row);
        gallery::Entities widgets;
        const std::vector<std::pair<std::string, SchemeColorRole>> colors {
            { "OnSurface", SchemeColorRole::OnSurface },
            { "OnSurfaceVariant", SchemeColorRole::OnSurfaceVariant },
            { "Primary", SchemeColorRole::Primary },
            { "Error", SchemeColorRole::Error },
        };
        for (const auto &[label, role]: colors) {
            widgets.push_back(builder.makeText(
                row, label, theme::TypeRole::BodyMedium,
                gallery::color(role)));
        }
        endRow(row, "Color", widgets);
    }

    // The other overload: an explicit font size, in dp. The role still
    // gives the weight and line height.
    {
        auto row = beginRow();
        Text::Builder builder(registry, *row);
        gallery::Entities widgets;
        for (const float size: { 12.0f, 18.0f, 28.0f }) {
            widgets.push_back(builder.makeText(
                row, std::to_string(static_cast<int>(size)) + " dp", size,
                gallery::color(SchemeColorRole::OnSurface)));
        }
        endRow(row, "Font size", widgets);
    }

    // The with... options: content, role and colour, then
    // registerEntity() attaches the text to the row.
    {
        auto row = beginRow();
        Text::Builder builder(registry, *row);
        auto widget =
            builder.withContent("Configured with the builder")
                .withTypeRole(theme::TypeRole::TitleMedium)
                .withColor(gallery::color(SchemeColorRole::Primary))
                .registerEntity(row);
        endRow(row, "with...", { widget });
    }

    // A text changed after creation. Each press writes a new content, as
    // HomeScene does with its status line.
    {
        auto row = beginRow();
        Text::Builder builder(registry, *row);
        _runtime = builder.makeText(
            row, "Waiting for a press", theme::TypeRole::BodyLarge,
            gallery::color(SchemeColorRole::OnSurface));

        entities::Button::Builder buttonBuilder(registry, *row);
        auto update = buttonBuilder.makeButton(
            row, "Update",
            [this]() {
                ++_updates;
                const std::string content = "Updated "
                    + std::to_string(_updates) + " time(s)";
                _runtime->setContent(content);
                gallery::logger("Text content: " + content)();
            },
            entities::Button::Color::Filled, entities::Button::Shape::Round,
            entities::Button::Size::Small, false);
        endRow(row, "After creation", { _runtime, update });
    }

    endPageWithBack("Text page", [this]() {
        goToScene<gallery::TextPage>();
    });
}
```

Only the Update button is interactive; the other rows are static.

| Click | Prints | On screen |
| --- | --- | --- |
| `Update` | `[gallery] Text content: Updated 1 time(s)`, then `2`, `3`, … | The `BodyLarge` text on its left changes to `Updated 1 time(s)`, and so on. |
| `Text page` | nothing | Returns to the family page, which shows Text with Icon, Image, TextField and Search. |
| `Home` | nothing | Returns to the start-up scene. |

## See also

- [guillaume `text.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/text.hpp):
  the widget and its builder.
- [guillaume `components/text.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/text.hpp):
  the content and font metrics.
- [guillaume `components/typography.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/typography.hpp):
  the role and the optional explicit size.
- Family page: [`TextPage`](../../src/scenes/gallery/TextPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
