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

### Authoring

#### Colour

_Source grade graphics_ should use ten bits-per-channel
red&ndash;green&ndash;blue&mdash;also known as _deep colour_&mdash;so
that sufficient colour information is available across all platforms.
Deep colour is important as it provides much higher fidelity of
luminance&mdash;which the human eye can easily pick up on&mdash;and it
provides depth to post-processing steps to prevent the incidence of
_colour banding_ in the final rendered output.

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

[1]: https://en.wikipedia.org/wiki/Sloot_Digital_Coding_System
