<div align="center">
    
     _____ _                _   _                      _____ 
    /  __ \ |              | | | |                    /  __ \
    | /  \/ |__   ___  __ _| |_| |__   _____  ________| /  \/
    | |   | '_ \ / _ \/ _` | __| '_ \ / _ \ \/ /______| |    
    | \__/\ | | |  __/ (_| | |_| |_) | (_) >  <       | \__/\
     \____/_| |_|\___|\__,_|\__|_.__/ \___/_/\_\       \____/

</div>

<div align="center">
  <h2>CheatBox-C Showcase</h2>
  <img width="900" src="./assets/linux.png">
</div>

---

| Features | Notes |
| :----- | :------ |
| **Interactive TUI** | Built with **[ncurses](https://fr.wikipedia.org/wiki/Ncurses)** for terminal-based navigation (**arrow keys, q/ESC to quit**) |
| **Scrolling & Panning** | Vertical and horizontal scrolling using **ncurses pads** |
| **JSON-Driven** | Content parsed with **[cJSON](https://github.com/DaveGamble/cJSON/tree/master)** library for easy cheatsheet management |
| **Color Theming** | Dynamic color pairs based on JSON config (yellow, blue, green, red, magenta) |
| **Text Wrapping** | String manipulation with **string.h** for description wrapping |
| **Rich Text Support** | Custom parser for inline color tags in ASCII logos |

## Motivation

I've see [Fatinul](www.linkedin.com/in/fatinul)'s post for [Cheatbox](https://github.com/fatinul/cheatbox) but I've seen it was in **`Python`** so I've recreate the same project but in **`C`** and with some extras features.

## Guide

> NOTE: Have `gcc` installed

<details>
<summary>👣 Steps</summary>

  1. Clone the repo first

```bash
git clone https://github.com/wirenux/cheatbox-c
cd cheatbox-c/
make run
```

> NOTE: You should see every available cheatsheets after run the code above

2. Create a json file with the domain name `(linux.json, docker.json, ..)` inside the `data/` directory

3. Edit the template below.

<details>
  <summary>📋 JSON template</summary>

| Key | Note |
| :----- | :------ |
| **LOGO** | The logo of the cheatsheet, only edit the string inside `[..]` of `"ascii"`. It uses [rich](https://rich.readthedocs.io/en/stable/appendix/colors.html) for color |
| **TITLE** | Similar guide with the LOGO, however not recommend to add any color |
| **STYLE** | `command_width`: left column of each box, `outer_width`: overall bento box width, `primary_color`: Overall color of border, TITLE, etc.. |
| **COMMAND** | Can see the boilerplate of Linux Basic Command. Just change the `command` & `description`. Can add as many as you want but recommended to have around 6 box/subdomain/category |

```json
{
  "LOGO": [
    {
      "ascii": [
        "    [bold black].--. [/]",
        "   [bold black]|[white]o[/][yellow]_[/][white]o[/] |[/]",
        "   [bold black]|[yellow]:_/[/] |[/]",
        "  [bold black]/[white]/   \\ [/]\\ [/]",
        " [bold black]([white]|     |[/] )[/]",
        "[yellow]/'\\_   _/`\\ [/]",
        "[yellow]\\___)=(___/[/]"
      ]
    }
  ],
  "TITLE": [
    {
      "ascii": [
        "    __    _                 ",
        "   / /   (_)___  __  ___  __",
        "  / /   / / __ \\/ / / / |/ /",
        " / /___/ / / / / /_/ />   <  ",
        "/_____/_/_/ /_/\\__,_/__/|__|  "
      ]
    }
  ],
  "STYLE": {
    "command_width": 8,
    "outer_width": 120,
    "primary_color": "yellow"
  },
  "Basic Commands": [
    {
      "command": "ls",
      "description": "List directory contents"
    },
    {
      "command": "cd",
      "description": "Change directory"
    },
    {
      "command": "pwd",
      "description": "Print working directory"
    }
  ],
  "File Operations": [
    {
      "command": "cat",
      "description": "Concatenate and display file contents"
    },
    {
      "command": "less",
      "description": "View file contents one screen at a time"
    },
    {
      "command": "grep",
      "description": "Search for text within files"
    }
  ]
}
```

</details>

After finish editing the `.json` file, run **`make run`** to choose your json file name

</details>

## Inspiration

`cheatbox-c` is inspired by [Cheatbox](https://github.com/fatinul/cheatbox)

## License

[MIT](./LICENSE)

<div align="center">
  <h3>Drop some star ⭐, would be really appreciated!</h3>
</div>
