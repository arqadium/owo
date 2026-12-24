# &Theta;&#974;&theta; asset production guide

This document serves as a primer for game asset production targeting the
&Theta;&#974;&theta; game engine. Basic domain knowledge is assumed for
each kind of asset production.

## Graphics

&Theta;&#974;&theta; only deals with two dimensional graphics. However,
it does provide for custom _fragment shader_ programs to be run where
hardware provides.

### Tilesets, tilemaps and pels

Graphics are constituted using a system of _tilesets_ and _tilemaps_ as
the concepts are understood on third and fourth generation video game
consoles. On top of this split architecture, &Theta;&#974;&theta;
introduces the concept of _pels:_ software-defined pixel units upon
which a rendering system can apply a _raster scaling factor_ to make the
pels into pixels as they would appear on the hardware. Fragment shader
programs are also written upon this pel-denominated geometry system and
executed post-scaling.

### Viewports

&Theta;&#974;&theta; offers a variable viewport with integer-factor
scaling; either in-filling or letterboxing can be selected at runtime
for aspect ratio correction. However, the variable viewport is within a
small set of well-defined base resolutions that are amenable to retro
styles and the lowest common denominator platforms the engine supports:

- **160p** &ndash; nominally 240&times;160
- **240p** &ndash; nominally 424&times;240
  - croppable to 400&times;240
  - croppable to 320&times;224
- **300p** &ndash; nominally 512&times;300
- **360p** &ndash; nominally 640&times;360

### Picture scaling

Game picture design accommodates these resolutions in concert. With
these constraints, tooling can help comprehensively visualise the look
and feel of any scene at the given base resolutions, how it changes with
the various cropping, in-filling or letterboxing possibilites, and how
it scales both with nearest neighbour pixel-perfect scaling and the
engine&rsquo;s _smart-perfect scaling_ algorithm using a non-identity
raster scaling factor. It also becomes practical to visualise and test
the various colour downsampling that may happen across different targets
and ensure that memory constraints are adhered to on lower-end hardware.

### Fragment shading

Hardware-accelerated fragment shading&mdash;sometimes referred to as
pixel shading&mdash;is provided by &Theta;&#974;&theta; on all targets
that run with OpenGL; to date, this is all targets except for the
Nintendo Game Boy Advance, Nintendo DS and Sega Mega Drive. The Sega
Saturn is a special case: whereas it does not provide anything like an
OpenGL-aspirant graphics core as the Dreamcast, Nintendo 3DS and modern
PCs do, it does provide unusually powerful 2D rendering hardware that
makes it possible to implement fragment shading in software. The extent
of this and its feasibility are still under investigation.

For OpenGL-accelerated targets, &Theta;&#974;&theta; utilises fragment
shaders in split pipelines to maximise hardware support. Since GLSL
requires unified shader pipelines in hardware, this means the engine
uses ARB assembly instead. Besides being more widely supported, the
choice of ARB over GLSL also encourages quality shader authorship with
its comparatively restricted programming model. &Theta;&#974;&theta;
generates ARB assembly strings from a to-be-determined source code so
they are deterministic in form, minified in size, and opaque in content
when referring to them in C code.

### Authoring
#### Colour

_Source grade graphics_ should use ten bits-per-channel
red&ndash;green&ndash;blue&mdash;also known as deep colour&mdash;so that
sufficient colour information is available across all platforms. Deep
colour is important as it provides much higher fidelity of
luminance&mdash;which the human eye can easily pick up on&mdash;and it
provides depth to post-processing steps to prevent the incidence of
colour banding in the final rendered output.

#### Asset composition

Graphical asset sources are composed using a system invented a decade
ago for Arqadium called Object Attribute Memory, or OAM, so named after
a similar concept of the same name in software development kits for
several Nintendo consoles including the Game Boy Advance. When using
&Theta;&#974;&theta;, OAM is understood as a graphical object
composition system that unifies the artistic composition of pictures
with their programmatic composition, allowing both immense space savings
and software-driven composition up to and including procedural
generation. OAM is the actualisation of the late Jan Sloot&rsquo;s
famous vapourware, the _[Sloot Digital Coding System][1],_ as it
generalises the principles behind tilesets and tilemaps so as to
&ldquo;violate Shannon&rsquo;s source coding theorem&rdquo; in the eyes
of a na&iuml;ve observer. Raster bitmaps and B&eacute;zier vectors can
serve as trivial primitives in OAM object construction, and they can be
overloaded and selected based on arbitrary runtime conditions for
completely custom, designer-driven scaling choices.

## Music and sound effects

As with the graphics and as is typical with third and fourth generation
video game consoles, &Theta;&#974;&theta; provides a MIDI-oriented sound
system that ingests instrument sample data and notation cue sheets at
runtime into a mixer. Sample data can be as low as 8 bits in resolution
and as high as 24 bits, and is always integral. Just as deep colour is
the baseline for source grade graphics, 24 bit samples are considered
_source grade audio_ for game productions using &Theta;&#974;&theta;.

The PCM sample data is the exclusive basis for music. To complement this
&Theta;&#974;&theta; provides an _auxiliary sound effects_ system that
uses the legacy third generation audio hardware in the Mega Drive and
Game Boy Advance to play back low-fidelity sound effects without needing
to interject them into the PCM mixer. More featureful hardware emulates
this as they are powerful enough to incorporate into the sound mixers.

## Business logic
### Frameworks

&Theta;&#974;&theta; is a general-purpose game engine. In contrast to
the turnkey expectations the public has with game engine products such
as Unity and Unreal Engine, &Theta;&#974;&theta; is not meant to have
video game titles built on top of it _directly._ Instead, the engine is
meant to be the target upon which a _game framework_ can be built, and
then a title is produced using that framework. While in practise many
games may end up requiring a framework built uniquely to them, the
separation of concerns is worth stressing as &Theta;&#974;&theta; is not
built to accommodate high-level concepts that may not apply to all kinds
of video game titles.

The expectation for framework authorship is using &Theta;&#974;&theta;
as a garden upon which a comprehensive game-specific engine is to be
built. Concretely, this involves authoring the framework in a managed
dialect of ANSI C code and publishing it monolithically with
&Theta;&#974;&theta; as its core dependency.

### Scripting

While not a universal accommodation for game titles, game scripting is
ubiquitous enough that it merits &Theta;&#974;&theta; for it to provide
a constrained scripting engine intended to be used by title developers.
To keep complexity minimal, an assembly-like command bytecode similar to
that of the Generation III Pok&eacute;mon core series games is provided.

For the avoidance of doubt, framework developers should avoid using its
furnishings directly. On the contrary, frameworks are to furnish the
scripting engine with its suite of commands and their parameter forms,
which ultimately call into native code and do as desired.

### Save data

&Theta;&#974;&theta; provisions 32KiB (exactly 32,768 bytes) for
&lsquo;save data&rsquo; which persists after power-off. This capacity
was chosen for two reasons:

1. it is the largest amount of save memory available to both the Mega
   Drive and the Game Boy Advance
2. Both the Mega Drive and Game Boy Advance additionally provide this
   capacity backed with long-lasting and energy-efficient FeRAM chips
3. FeRAM-backed SRAM does not demand complex pseudo-streaming algorithms
   on the Game Boy Advance like Flash-backed SRAM does, thereby allowing
   &Theta;&#974;&theta; to avoid maintaining a shadow copy of the save
   data in working RAM

For more featureful hardware targets, this 32KiB becomes the size of a
save data instance or module, and frameworks can provide awareness for
rotating or changing out the modules in-game. This gels nicely with
emulators making it practical to change save files as it is basically
the same feature for players.

### Lifecycle management

&Theta;&#974;&theta; implements a cooperatively managed task system for
executing business logic that is, at a minimum, driven by interrupts. On
hosted targets this will be accomplished using operating system support
routines that make event-driven logic practical with straightforward
process yielding for sane power usage.

[1]: https://en.wikipedia.org/wiki/Sloot_Digital_Coding_System
