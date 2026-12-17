*Document Written By: Ralph Desir*

### Description

The `Integer` object is part of Ruby's Core API, but it's extended here to meet some common cases in game development.

### Ancestors

+ `Object`
    + `Numeric`

### Instance Methods

```ruby
4.backward limit
```

This method decrements the `Integer` by `1` and cycles back to the number specified by `limit` if the `Integer` is `0`.
This is useful for implementing menus.

Below is an example of how this might be used:

```ruby
# Imagine the limit being the number of options in a menu, and the integer being the current index.

4.backward 4 # => 3
3.backward 4 # => 2
2.backward 4 # => 1
1.backward 4 # => 0
0.backward 4 # => 4
```

### Return

`Integer`

```ruby
0.forward limit
```

This method increments the `Integer` by `1` and cycles back to the number `0` if the `Integer` is `limit`. This is useful for
implementing menus.

Below is an example of how this might be used:

```ruby
# Imagine the limit being the number of options in a menu, and the integer being the current index.

0.forward 4 # => 1
1.forward 4 # => 2
2.forward 4 # => 3
3.forward 4 # => 4
4.forward 4 # => 0
```

### Return

`Integer`
