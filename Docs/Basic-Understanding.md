*Document Written By: Ralph Desir*

## Basic Understanding

### Introduction

Although *The Platform* is for general-purpose programming, it did start out its life as a game engine, and so
it's still useful to open up this document describing it in those terms.

The primary concern of most game developers, whether they are developing libraries, engines, or a game, by itself is graphics.
My primary concern however, is gameplay. This distinction is important because, what primarily concerns us, is what also lays
down the foundations for every technical and design decision we make, which has an impact on the player's experience with our
games! People who pay a lot of attention to gaming can see that games made with a particular game engine have a particular
look and feel. For instance, the complexity of the *Playstation 2's* architecture led much of that console generation's devs
to using *RenderWare*, and *RenderWare* games all have a distinct look and feel, even though each game is different.

For a good comparison, check out *Star Wars: Super Bombad Racing*(made in RenderWare) vs *Star Wars: Battlefront*(made in
Zero). You'll see how distinct they look and feel when compared to each other, compare *Star Wars: Super Bombad Racing* to
*Burnout*, which was also made in RenderWare, and you'll their similarities. These distinctions might not be obvious, but
subtle details like these have a much bigger and deeper impact, than most consider. Graphics being the primary concern was
always an arbitrary concern, in my opinion and has had an impact on not just the design of game engines, but also the types
of games that are made, how games are played, computer architectures, and spending habits, gamers expect to pay through the
nose because games are expected to always push graphical limits. I fundamentally reject this premise!

To me gameplay is more fundamental! A game can exist on a piece of white paper and in your imagination, there is nothing
fundamental about needing the latest graphics hardware just to be entertained. How many innovative game ideas have we missed
out on because of this premise? From the stand point of software and high technology I considered these to be more important:

+ Modifiability
+ Shareability
+ Easy to code, for both developers and modders/players alike!
+ Games can be played and developed anywhere!

I will go over each of these in the section labeled **The Four Points**, and after that I'll cover *The Platform's* basic
**Architecture**.

### The Four Points

1) **Modifiability** is pivotal to gameplay because it allows for a greater degree of replayability. Being creative with the
games you love can be just as fun, if not more fun than playing the game itself! This also increases the lifespan of games
both for preservation reasons but also because the player isn't locked in to one experience of it!

2) **Shareability** is a major way for games to spread, this is not only good for the players, but it also has serious
marketing value! Shareability also enables the distributing modifications, tools, and other creations.

3) **Easy to code** enables many potential things, chief among them is modifiability! Ease of development isn't exclusively
about making things convenient for professional developers. It's also about lowering the barrier to entry for players who
want to experiment, create modifications, or develop their own games, tools, or other creations that haven't even been
thought of yet.

4) **Games can be played and developed anywhere!** after all, why should you need the latest hardware to be entertained, or
to create!

---

### Architecture

```
----------    ----------------------------------------------------
|Start.rb| <- |Other Scripts | Native Extension(Dynamic Library) | 
----------    ----------------------------------------------------
      | Binary Executable & Static Library
----------------------
|Platform API | mruby|
----------------------
      |
------------------
| Internal C API |
------------------
      | Dynamic Library
--------------------     --------
|SDL3 | SDL3_mixer | <-> |Physfs|
--------------------     --------
```

The Platform is basically a *Ruby interpreter* based on *mruby*, which is a minimalistic Ruby implementation designed
to be customized, to be lightweight and to have a low-memory footprint. Your games, tools, or APIs are written as Ruby scripts
and run on The Platform executable. Native plugins are also possible as well using the *PlatformNDK* which are a number of
header files installed with each Platform build and depends on the same dependencies as The Platform build itself, plus
whatever else you choose to add to it.

The *Platform API* is an external Ruby interface to the internal C API, which itself is built on top of `sdl3`, `sdl3_mixer`
and `physfs`. The Platform API is made up of a few subsystems, the General Subsystem, Graphics Subsystem, Inputs Subsystem, and
Audio Subsystem. Each of them is optional, except for the General Subsystem. They are all used by default, but there are a few
environment variables that can be used to turn a specific subsystem off. This gives The Platform more flexibility and
systems a greater level of control over what can be done with The Platform. Using these environment variables selectively
can save some memory by simpley not defining the classes and modules that are defined in specific subsystems, but it also
cuts off the chances of accidentally using code that just won't work in certain environments. For example running graphics
code on The Platform in a headless server wouldn't work, so you can turn it off in such an environment. One way it's used
within The Platform project itself, is to isolate and run tests, but I'm sure you can think of other ways to use this!

What I wrote in the `CONTRIBUTING.md` document explains this very well:

> In a typical *Ruby* interpreter you might expect to pass script(s) as an argument to the interpreter like this: `ruby foo.rb`
but command-line arguments are reserved for the scripts alone, not for The Platform. This is because the code *is the
interface*. The Platform executable uses environment variables that it recognizes as well as ones that SDL3 recognizes to
influance how it runs but that's it, in terms of user-interface.

The `platform-mruby` component is a custom mruby build with most of Ruby's [*Core API*](https://mruby.org/docs/api/) built-in.
Here is a list of the `mrbgems`(mruby's package management system) in `platform-mruby`:

+ [`stdlib`](https://github.com/mruby/mruby/blob/master/mrbgems/stdlib.gembox)
    + Much of Ruby's Standard Library
+ [`metaprog`](https://github.com/mruby/mruby/blob/master/mrbgems/metaprog.gembox)
    + Ruby's Metaprogramming Features
+ [`mruby-pack`](https://github.com/mruby/mruby/tree/master/mrbgems/mruby-pack)
    + Extensions For Handling Binary Data
+ [`mruby-sprintf`](https://github.com/mruby/mruby/tree/master/mrbgems/mruby-sprintf)
    + A String Formatting Method
+ [`mruby-random`](https://github.com/mruby/mruby/tree/master/mrbgems/mruby-random)
    + A Pseudo-Random Number Generator
+ [`mruby-struct`](https://github.com/mruby/mruby/tree/master/mrbgems/mruby-struct)
    + Ruby's `Struct` class

Any one of these can be changed, because mruby itself is modifiable.

The Runtime Dependencies, are the backbone of The Platform. They are used to implement the internal C API, that
the Platform API is an interface to. Developers can also write their own extensions using them alongside the PlatformNDK!
Below is a brief description of each:

+ [`sdl3`](https://wiki.libsdl.org/SDL3/FrontPage)
    + Cross-platform multimedia library
    + Provides a unified API for graphics, input, audio, and other platform facilities
+ [`sdl3_mixer`](https://wiki.libsdl.org/SDL3_mixer/FrontPage)
    + Audio mixing library for SDL3
    + Provides additional functionality for playing and mixing audio
+ [`physfs`](https://wiki.icculus.org/PhysicsFS3/FrontPage)
    + Abstract virtual filesystem; provides a unified interface for accessing files from directories, archives, and other
    sources

---

### Details Of The Architecture's Design

By default The Platform is designed to be modded. It's just as important for players to be able to *code* their
games as the developers. Ruby was chosen for this reason! Ruby is flexible and easy to learn and write! The Platform is
**NOT** designed to run libraries and packages like *MRI* does with *RubyGems* or *Javascript* does with *NPM*.
It's developed for how game studios(indie or AAA) actually develop games; they build frameworks to re-use and upgrade.
A studio developing open-world games, doesn't need the same things that a studio developing first person shooters need.
This design makes it trivial to unite tool development with game development! A game can have a specific graphics
editing tool, be just a menu option away while editing the game in the same window! These tools can easily be left in the
game for modders/players to use them! ***As you can see modding is a first class citizen!*** Lastly, game development as
well, as game playing shouldn't be such an expensive hobby! So The Platform is built with mruby's
[vm](https://github.com/mruby/mruby/blob/master/doc/internal/architecture.md#virtual-machine) which allows games to run with
a very low-memory footprint. Games made with this framework are a good fit for the beefiest gaming rigs, as well as a simple
Raspberry PI! Games can be made and played anywhere! So to summarize, The Platform is made to be:

+ Trivially modded
+ Easily Shareable
+ Easy to code for both developers and modders/players alike!
+ Games can be played and developed anywhere!

If one really wanted to for whatever reason a game can be made to be more proprietary, and if one really wanted to(there may
be good reasons for that, I don't know.) This can be done by:

+ Compiling the scripts into bytecode
+ Packing the project in a custom encrypted archive format
+ etc.

In reguards to the above case of using The Platform to create proprietary software, I think I said it best in the
`CONTRIBUTING.md` document:

> Lastly, interpreters are ostensibly open platforms, but The Platform doesn't have to be. If so desired, one can reap the
benefits of the fast development provided by the on-the-fly execution of programs, and ship a custom propritary archive
using Physfs. The Platform interpreter can also run compiled bytecode, so for some developers an ideal shippment may
be byecode in an encrypted archive format. I personally don't recommend this, because things like this are basically a cat
and mouse game, but I understand that for some it may not be a choice, higher ups may demand it, so I give a way to do it.

---

### Where to get it?

If you have any game made to run on the platform then you'll trivially have a copy that you can take and do what you want
with. The Platform itself uses the [MIT LICENSE](https://github.com/ralph-builds-exe/Platform/tree/stable?tab=MIT-1-ov-file), which means you can use it for both fun or for profit
(hopefully both.) If you also use code from another project as well, then be aware of their licensing terms! Also, I don't
distribute any official pre-built binary packages. You must [compile from source](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Build-From-Source.md)!

---

### Conclusion

This Platform has a **VERY** opinionated design, so it won't be for everybody but if anything in the above sections are
appealing to you, then give it try! Game development should be fun, and should be able to be done on any kind of computer.
Why does one need the latest and "greatest" metal to play or develop games anyway? Games on our old GameBoys were more fun
than many of these pay-to-win, lootbox-driven games of today! Screw DRM! Game should be shareable between friends(although
I wouldn't trust randos online, unless it's coming from a trusted platform or vendor)! Anyways happy hacking!
