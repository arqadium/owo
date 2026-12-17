# &Theta;&#974;&theta; Game Engine

Pronounced **/THOth&rsquo;/**, with a long **o** as in _loaf_ or _post._
Always written as &lsquo;&Theta;&#974;&theta;&rsquo;, unless your
keyboard fails[^1], in which case &lsquo;Thoth&rsquo; may substitute.

Created by Alexander Nicholi  
Copyright &copy; 2019-2026 Alexander Nicholi  
Released under [BSD-3-Clause][1].

## Introduction

Welcome to the source code repository for the **&Theta;&#974;&theta;
Game Engine**! This engine provides general-purpose facilities for
making high colour[^2] two-dimensional video games.

The **Sega Genesis** and **Nintendo Game Boy Advance** have been chosen
as _lowest common denominator_ platforms, beyond which
&Theta;&#974;&theta; supports the **Sega Saturn**, **Sega Dreamcast**,
**Nintendo DS** and **Nintendo 3DS** successively. The engine also runs
on most **PC operating systems** that support OpenGL 1.3+ with ARB
fragment and vertex shaders, including Windows 95/98/Me (i386), Windows
NT 3.5+ (i386), Windows NT 5.2+ (x86-64), Mac OS X 10.4+ (PowerPC 32-bit
and x86-64), macOS 11+ (AArch64) and GNU/Linux (x86-64 and AArch64).

The general capabilities provided by &Theta;&#974;&theta; are universal
across platforms, although some secondary features may require more
capable systems to appear.

### Copyright, trademarks and patents

&Theta;&#974;&theta; is released under the **3-clause BSD licence**. The
full terms are available in the [COPYING](./COPYING) file. Facts to bear
in mind regarding intellectual property rights surrounding the project
include:

1. &Theta;&#974;&theta; enforces the [Developer Certificate of
   Origin][2], or DCO, as promulgated by the Linux Foundation and its
   contributors; see the [CONTRIBUTING](./CONTRIBUTING.md) file for more
   information.
2. The project does not enforce any additional or alternative terms upon
   contributors regarding copyright&mdash;terms sometimes entitled
   &lsquo;Contributor Licence Agreements&rsquo;&mdash;beyond those
   contained in the DCO.
3. Contributions are not conveyed with any notion of assignment of
   copyright to the extent this concept is legally applicable; all
   contributors retain ownership of the copyright of their work.
4. Although &Theta;&#974;&theta; is [Free Software][3], the 3-clause BSD
   licence in particular prohibits using the names of copyright holders
   (ergo, authors and/or contributors) to promote works derived from it
   without _prior written permission._
5. In a similar vein, &Theta;&#974;&theta; may be protected by implicit
   trademarks according to the laws of the United States; please do not
   use the project&rsquo;s name or likeness without _prior written
   permission,_ or unless and until a trademark usage policy is set up
   and promulgated by the project&rsquo;s creator.
6. &Theta;&#974;&theta; does not intend to infringe on any software
   patents and does not do so to the best of its creator&rsquo;s
   knowledge; consistent with section (b) of the [DCO][2], all
   contributors implicitly warrant the same as a part of affirming they
   have the right to submit their contributions to the project.

## Architecture

Developing an engine with such a vast diversity of hardware support is
made practical by making bold and intelligent choices at design time: in
this case, selecting solely for the unusually high hardware design
similarity of the Sega Genesis and the Nintendo Game Boy Advance. This
was caused by the latter&rsquo;s design being a carry-over of the Super
Nintendo Entertainment System to an extent suprising for an ARM-powered
handheld console with an LCD, and thereupon the Super Nintendo&rsquo;s
more obvious contemporaneousness with the Genesis and their consumer
television application. As a result, &Theta;&#974;&theta; deals with
8&times;8 tiles, a reducible 30-bit RGB101010 colour depth with 4-bit
paletting, and a sprite object and effects system that only leaves a
minor difference in screen resolution to be designed around downstream.
Sound is conveyed using reducible 24-bit PCM samples with a supplemental
suite of analogue processors, with the CPUs of each providing ample
processing power to support a well-optimised run-time PCM sound mixer.

From this common baseline, support is easy to extend since the Nintendo
DS provides a superset of the Game Boy Advance&rsquo;s capabilities and
all remaining platforms provide direct colour rendering and a PC97-like
sound system upon which the tile paradigm, effects systems and audio
mixing can be implemented.

### Enhanced features

Beyond the baseline consoles, &Theta;&#974;&theta; provides an enhanced
feature set that includes generally higher limits on hardware resources
and a _graphics shader_ provision built around the original OpenGL
Architecture Review Board assembly language, or ARB assembly, as
feature-checked with `ARB_fragment_program` and `ARB_vertex_program`.
The Sega Saturn is special-cased so that its powerful 2D provisions are
leveraged to emulate the enhanced shaders features, and platforms such
as the Sega Dreamcast and Nintendo 3DS which do not support the API
requirements to the letter yet use chips built for OpenGL acceleration
are accommodated with hand-holding as necessary.

[^1]: On Unices running X11 or X-compatible display systems, use the
      Unicode codepoint insertion keyboard shortcut pattern of
      <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>U</kbd>
      <small>(release)</small> followed by the codepoint in hexadecimal.
      On Microsoft Windows and Apple macOS, the same effect can be
      achieved by holding down <kbd>Alt</kbd><sup>(Windows)</sup>
      <kbd>Option</kbd><sup>(macOS)</sup>, typing out the codepoint as
      four digits (include the leading zeroes) in hexadecimal, and
      releasing the key. The Unicode codepoints for writing
      &Theta;&#974;&theta; are, in sequence: <code>U+0398</code>
      <code>U+03CE</code> <code>U+03B8</code>. In HTML and XML,
      <code>&amp;Theta;&amp;#974;&amp;theta;</code> will work.
[^2]: 16 bits of colour per pixel; typically, 15-bit RGB555 (5 bits per
      channel).

[1]: https://opensource.org/license/BSD-3-clause
[2]: https://developercertificate.org/
[3]: https://www.gnu.org/philosophy/free-sw.html.en
