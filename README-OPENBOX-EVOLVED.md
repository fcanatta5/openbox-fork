# Openbox Evolved 3.7.3

Bundle local do Openbox para Arch Linux, preservando a leveza do Openbox/X11 e adicionando melhorias visuais, saneamento de defaults e limpeza de componentes legados.

## Principais melhorias

- Popup do `Alt+Tab` modernizado:
  - animação de entrada/saída com escala + slide;
  - easing mais suave;
  - duração configurável por XML;
  - ícones maiores por padrão;
  - variável `OPENBOX_DISABLE_ANIMATIONS=1` para desligar animações sem editar XML.
- Animações de iconify/restore atualizadas para usar tempo monotônico de GLib, evitando APIs antigas baseadas em `GTimeVal`.
- Autostart XDG portado de Python 2 para Python 3, com parsing seguro de `Exec=` sem shell e suporte correto a field codes do padrão `.desktop`.
- Autostart da sessão reescrito em POSIX shell com quoting seguro, fallback de wallpaper e opt-out via `OPENBOX_SKIP_XDG_AUTOSTART=1`.
- `menu.xml` substituído por um menu enxuto e moderno, sem entradas antigas de GNOME/KDE/OpenOffice/Konqueror.
- `rc.xml` revisado com atalhos modernos:
  - `Super+Enter`: terminal;
  - `Super+R`: launcher;
  - `Super+B`: navegador;
  - `Super+F`: gerenciador de arquivos;
  - `Print`: screenshot com fallback `maim`/`scrot` via `openbox-evolved-run screenshot`;
  - `Super+Left/Right/Up/Down`: tiling/maximize rápido;
  - `Ctrl+Alt+R`: reconfigure;
  - `Ctrl+Alt+Q`: sair.
- Instalador de temas simplificado: copia dinamicamente toda a árvore `themes/`, sem lista fixa quebradiça.
- Helpers novos:
  - `openbox-evolved-doctor`, para diagnosticar binário, XML, compositor e temas recomendados;
  - `openbox-evolved-run`, para centralizar fallbacks modernos de terminal, launcher, navegador, arquivos, screenshot e compositor;
  - `openbox-evolved-setup`, para instalar defaults por usuário com backup automático.
- Empacotamento Arch incluído em `packaging/arch/`.

## Opções novas/alteradas em `rc.xml`

```xml
<theme>
  <name>OB-Catppuccin-Mocha</name>
  <animateIconify>yes</animateIconify>
  <animateWindowSwitch>yes</animateWindowSwitch>
  <windowSwitchAnimationMs>140</windowSwitchAnimationMs>
  <windowListIconSize>56</windowListIconSize>
</theme>
```

## Temas recomendados incluídos

- `OB-Catppuccin-Mocha` — default do bundle.
- `OB-Tokyonight-Dark`
- `OB-Dracula`
- `OB-Nordic`
- `OB-Gruvbox-Dark`
- `OB-Arc-Dark`
- `OB-Fluent-Dark`
- `OB-Everforest-Dark`
- `OB-Kanagawa`
- `OB-Nightfox-Dark`

Para trocar o tema manualmente, edite `~/.config/openbox/rc.xml` ou `/etc/xdg/openbox/rc.xml`, altere `<name>...</name>` e rode:

```bash
openbox --reconfigure
```

## Build no Arch Linux

```bash
cd openbox-evolved-3.7.2
./packaging/arch/build-local-package.sh
sudo pacman -U packaging/arch/build/openbox-evolved-*.pkg.tar.zst
```

Dependências opcionais úteis para a experiência completa:

```bash
sudo pacman -S picom rofi dmenu alacritty kitty maim scrot xdg-utils xdg-user-dirs libnotify python-pyxdg obconf
```

## Build manual sem pacote

```bash
./bootstrap
./configure --prefix=/usr --sysconfdir=/etc --libexecdir=/usr/lib/openbox \
  --enable-startup-notification --enable-xcursor --enable-imlib2 --enable-librsvg
make
sudo make install
```

## Diagnóstico pós-instalação

```bash
openbox-evolved-doctor
```

Para aplicar os defaults por usuário, incluindo `picom.conf` recomendado:

```bash
openbox-evolved-setup
openbox --reconfigure
```

## Observação sobre animações

Openbox é um window manager X11, não um compositor. A animação embutida aqui é propositalmente leve e atua no popup do `Alt+Tab` e na geometria de iconify/restore. Transparência real, blur, sombras e animações compositor-level dependem de `picom` ou compositor equivalente.

Para desativar animações sem editar XML:

```bash
OPENBOX_DISABLE_ANIMATIONS=1 openbox --replace
```

## Validação rápida do bundle

```bash
PYTHON=/usr/bin/python3 scripts/validate-bundle.sh
```

Essa validação checa sintaxe Python, XML e shell. O build/link completo continua sendo feito pelo `makepkg` no Arch Linux.

### Arch build fix notes

This corrected bundle includes `arch-build-fixes.patch` and `arch-build-fixes-v2.patch`.  The second patch fixes the `tools/obxprop/obxprop.c: fatal error: glib.h: No such file or directory` failure by adding the missing GLib/X11 compile and link flags to `Makefile.am`.

Tema padrão entregue: `easy-modern`.
