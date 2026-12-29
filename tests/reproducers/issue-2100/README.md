# The steps of #2100

The programs are those of the [report](https://github.com/aros-development-team/AROS/issues/2100), by tomaszstaniak: `stdprobe`, `glstdprobe` (the same with `-DWITH_GL -lGL`), `glink`, `ol`, and `pc`. They are not copied here. `big` is any program with 1.5 MB of constant data that prints two lines. Results: [the page](../../../docs/issue-2100-revisited.md).

From one Shell, after a fresh start. **The opener must write to the console, not to a file,** and the stack size matters: the fault needs the next program to get the same place in memory as the opener. `RAM:prov` shows it: `retaddr` has to be the same for `gl` and `a1` to `a3`. If it is not, the run says nothing.

```
Stack 1000000
stdprobe b1 RAM:prov >RAM:b1
glstdprobe gl RAM:prov
stdprobe a1 RAM:prov >RAM:a1
stdprobe a2 RAM:prov >RAM:a2
stdprobe a3 RAM:prov >RAM:a3
big >RAM:a4
Type RAM:prov
Type RAM:b1
Type RAM:a1
Type RAM:a2
Type RAM:a3
Type RAM:a4
```

For FreeType, `stdprobe op RAM:prov` and `ol freetype2.library` take the place of `glstdprobe`. **With the fault, `a1` to `a4` are empty** and their text is on the console. Umask and memory: `r1driver sequence`, `exit`, `pool` in [`../r1`](../r1).
