*Document Written By: Ralph Desir*

### Audio Subsystem

The Audio Subsystem defines the following classes and modules:

+ Modules
    + [`Mixer`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/MixerModule.md)
- Classes
    + [`AudioRecorder`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/AudioRecorderClass.md)
    + [`Sound`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/SoundClass.md)
    + [`Location`](https://github.com/ralph-builds-exe/Platform/blob/stable/Docs/Audio-Subsystem/LocationClass.md)

When the Audio Subsystem is enabled, it defaults to this configuration:

- Frequency
    - `44100`
- Format
    - Signed `16`-bit Integer
    - Values range from `-32768` to `32767`
- Channels
    - `2`(Stereo)

The above defaults best suite modern PC's. The frequency for instance can be changed to better suite low-power device as,
a lower frequency is less taxing on the cpu.
