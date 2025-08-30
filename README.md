# dumb-terminal-art

A C program that prints images directly in the terminal using ASCII or block characters with ANSI escape codes for colors. Just something I thought was cool. Requires a true-color terminal (e.g., Windows Terminal works).

For small images, use the half-block rendering functions — they look good in a normal terminal because character height is roughly twice its width. 

For larger images, you may need to adjust terminal settings. For me, on the Windows Terminal, the best results were achieved with the following settings — Font: CaskaydiaMono Nerd Font, Font size: 1, Line height: 0.75

## Quick Start

```bash
gcc main.c -o main.out -lm
./main.out <image-file>
```

## Future Ideas

- Support rendering of videos/GIFs in the terminal
- Add command-line arguments for customization

## License

This project is released under the MIT License. See [LICENSE](LICENSE) for details.