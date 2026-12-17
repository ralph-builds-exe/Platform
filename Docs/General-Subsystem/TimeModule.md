*Document Written By: Ralph Desir*

## Time Module

The Time Module provides methods for getting formatted time, and perform conversions from one type of time to
another type of time(e.g. from nanoseconds to seconds).

### Constants

+ `MAX`
    + Kind: `Integer`
+ `MIN`
    + Kind: `Integer`
+ `DATE_FORMAT_YYYYMMDD`
    + Kind: `Integer`
+ `DATE_FORMAT_DDMMYYYY`
    + Kind: `Integer`
+ `DATE_FORMAT_MMDDYYYY`
    + Kind: `Integer`
+ `FORMAT_24HR`
    + Kind: `Integer`
+ `FORMAT_12HR`
    + Kind: `Integer`

### Methods

+ [`Time.now`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimeModule.md#definition)
+ [`Time.format_date`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimeModule.md#definition-1)
+ [`Time.format`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimeModule.md#definition-2)
+ [`Time.to_seconds`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimeModule.md#definition-3)
+ [`Time.to_nanoseconds`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/General-Subsystem/TimeModule.md#definition-4)

---

### Definition

```ruby
Time.now time=-1, use_local=true
```

Unless `time` is supplied, then the current time is returned. The `use_local` argument can be optionally set to `false` it
uses Universal Coordinated Time(UTC) time.

### Return

`Hash`

The returned `Hash` includes the following:

+ `year`
    + Kind: `Integer`
+ `month`
    + Kind: `Integer`
+ `day`
    + Kind: `Integer`
+ `hour`
    + Kind: `Integer`
+ `minute`
    + Kind: `Integer`
+ `second`
    + Kind: `Integer`
+ `nanosecond`
    + Kind: `Integer`
+ `day_of_week`
    + Kind: `Integer`
+ `utc_offset`
    + Kind: `Integer`

---

### Definition

```ruby
Time.format_date
```

### Return

`Integer`

One of these values is returned:

+ `Time::DATE_FORMAT_YYYYMMDD`
    + Kind: `Integer`
+ `Time::DATE_FORMAT_DDMMYYYY`
    + Kind: `Integer`
+ `Time::DATE_FORMAT_MMDDYYYY`
    + Kind: `Integer`

---

### Definition

```ruby
Time.format
```

### Return

`Integer`

These values are returned:

+ `Time::FORMAT_24HR`
    + Kind: `Integer`
+ `Time::FORMAT_12HR`
    + Kind: `Integer`

---

### Definition

```ruby
Time.to_seconds time
```

Convert nanoseconds to seconds.

### Return

`Integer`

---

### Definition

```ruby
Time.to_nanoseconds time
```

Convert seconds to nanoseconds.

### Return

`Integer`
