*Document Written By: Ralph Desir*

The term *"property"* is used to describe certain methods in The Platform API that are designed as getter/setter pairs,
that take advatange of attribute accessors for simplcity.

Instead of doing a pattern like this, where you have to set a variable everytime before setting the color:

```ruby
color = Color.new
red   = 255

red += 1

color.set(red, 0, 0)
```

You can just set the color.

```ruby
color = Color.new

color.red += 1
```

This is important for the classes and modules that use them because, they may be changing their values in succession so
using attribute accessors means you can syntactically treat the method like a variable and use operators like `+=` or `-=`
directly on them, in some cases where they apply(e.g. on properties that hold an `Integer`).

#### Example: This example shows how properties make successive state advancement simple.

```ruby
image.dest.x += speed
image.dest.y += gravity

image.update
```
