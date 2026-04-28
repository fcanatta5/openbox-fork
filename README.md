# Openbox Evolved 3.7.3

![Version](https://img.shields.io/badge/version-3.7.3-blue)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20X11-informational)
![Build](https://img.shields.io/badge/build-Autotools-lightgrey)
![Package](https://img.shields.io/badge/package-Arch%20Linux-1793d1)
![License](https://img.shields.io/badge/license-GPL--2.0--or--later-green)

**Openbox Evolved** é um bundle/fork local do Openbox focado em manter a filosofia original do Openbox — leveza, controle por XML e compatibilidade X11 — enquanto entrega defaults modernos, temas curados, atalhos prontos, helpers de sessão e correções de build para ambientes Arch Linux atuais.

Este repositório parte da base Openbox 3.7.3 e adiciona melhorias específicas para uso diário em desktops minimalistas, principalmente em instalações Arch/Arch-based.

---

## Índice

- [Visão geral](#visão-geral)
- [Principais recursos](#principais-recursos)
- [O que mudou nesta versão](#o-que-mudou-nesta-versão)
- [Requisitos](#requisitos)
- [Instalação no Arch Linux](#instalação-no-arch-linux)
- [Build manual](#build-manual)
- [Pós-instalação](#pós-instalação)
- [Atalhos padrão](#atalhos-padrão)
- [Helpers incluídos](#helpers-incluídos)
- [Temas](#temas)
- [Configuração](#configuração)
- [Validação e testes](#validação-e-testes)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Troubleshooting](#troubleshooting)
- [Contribuição](#contribuição)
- [Licença](#licença)
- [Créditos](#créditos)

---

## Visão geral

Openbox Evolved é uma versão modernizada do Openbox para sessões X11. O objetivo não é transformar o Openbox em um desktop environment completo, mas sim entregar uma base pronta para uso com:

- configuração padrão mais atual;
- menu limpo e sem entradas legadas;
- tema padrão moderno;
- atalhos de teclado úteis para terminal, launcher, browser, arquivos, screenshot e tiling simples;
- scripts auxiliares para setup, diagnóstico e fallbacks;
- suporte melhorado a ambientes Arch Linux atuais;
- correções de compatibilidade com GLib/Autotools recentes.

O Openbox continua sendo um window manager X11 leve. Efeitos como sombras, transparência, fade, cantos arredondados e blur dependem de um compositor externo como `picom`.

---

## Principais recursos

### Experiência visual moderna

- Tema padrão: `easy-modern`.
- Árvore de temas curada instalada dinamicamente a partir de `themes/`.
- Popup do `Alt+Tab` em modo de ícones por padrão.
- Ícones maiores no seletor de janelas: `56px` por padrão.
- Animação leve no popup do `Alt+Tab`, com escala, slide e easing.
- Animação de iconify/restore baseada em tempo monotônico de GLib.
- Perfil `picom` incluído para sombras, fade, opacidade e cantos arredondados.

### Defaults mais seguros e atuais

- `openbox-xdg-autostart` portado para Python 3.
- Execução de entradas `.desktop` sem shell, usando `subprocess.Popen(argv)`.
- Expansão segura de field codes do padrão freedesktop (`%i`, `%c`, `%k`, `%u`, `%f` etc.).
- `openbox-autostart` em POSIX shell, com quoting seguro.
- Opt-out do XDG autostart via variável de ambiente.
- Fallback de wallpaper via `hsetroot`, `esetroot` ou `xsetroot`.

### Integração prática

- Empacotamento local para Arch Linux em `packaging/arch/`.
- Script de build local com `makepkg`.
- Helper para aplicar defaults do usuário com backup automático.
- Helper de diagnóstico pós-instalação.
- Helper central para executar terminal, launcher, browser, arquivos e screenshot com fallbacks.

---

## O que mudou nesta versão

### 3.7.3

- Adicionado `openbox-evolved-run` para centralizar comandos usados por `rc.xml` e `menu.xml`.
- Adicionado `openbox-evolved-setup` para instalar defaults em `~/.config/openbox` com backup.
- Adicionado `openbox-evolved-doctor` para diagnóstico de ambiente.
- Adicionado perfil `extras/picom/openbox-evolved.conf`.
- Adicionado `scripts/validate-bundle.sh` para validação rápida do bundle.
- Restaurada a árvore `tools/`, incluindo `obxprop` e `themeupdate`.
- Integrado o tema `easy-modern` como padrão.
- Corrigidos problemas de build no Arch relacionados a GLib, X11, Autotools e arquivos ausentes.
- Modernizado `themeupdate.py` para Python 3.
- Removidas fragilidades de comandos inline em XML, substituindo por helper dedicado.

Consulte também:

- [`CHANGELOG-OPENBOX-EVOLVED.md`](CHANGELOG-OPENBOX-EVOLVED.md)
- [`BUILD-FIXES.md`](BUILD-FIXES.md)
- [`CORRECAO-BUNDLE-2026-04-27.md`](CORRECAO-BUNDLE-2026-04-27.md)

---

## Requisitos

### Runtime principal

O pacote Arch declara as seguintes dependências principais:

- `glib2`
- `libxml2`
- `pango`
- `libx11`
- `libxext`
- `libxinerama`
- `libxrandr`
- `libxcursor`
- `libsm`
- `startup-notification`
- `imlib2`
- `librsvg`
- `python`

### Build

Para compilar localmente no Arch Linux:

```bash
sudo pacman -S --needed \
  base-devel autoconf automake gettext libtool pkgconf \
  glib2 libxml2 pango libx11 libxext libxinerama libxrandr \
  libxcursor libsm startup-notification imlib2 librsvg python
```

### Dependências opcionais recomendadas

```bash
sudo pacman -S --needed \
  obconf tint2 picom python-pyxdg rofi dmenu \
  alacritty kitty maim scrot xdg-utils xdg-user-dirs libnotify
```

Função de cada opcional:

| Pacote | Uso |
|---|---|
| `obconf` | Editor gráfico de configuração/tema do Openbox |
| `tint2` | Painel leve comum em sessões Openbox |
| `picom` | Compositor para sombras, transparência, fade e cantos arredondados |
| `python-pyxdg` | Suporte completo ao XDG autostart |
| `rofi` | Launcher moderno para `Super+R` |
| `dmenu` | Fallback de launcher |
| `alacritty`, `kitty` | Terminais modernos para `Super+Enter` |
| `maim`, `scrot` | Screenshot com a tecla `Print` |
| `xdg-utils` | Integração com `xdg-open` para browser e arquivos |
| `xdg-user-dirs` | Descoberta do diretório de imagens/screenshot |
| `libnotify` | Notificações de desktop via `notify-send` |

---

## Instalação no Arch Linux

### 1. Clonar ou entrar no diretório do projeto

```bash
git clone https://github.com/SEU-USUARIO/openbox-evolved.git
cd openbox-evolved
```

Se estiver usando o bundle extraído diretamente:

```bash
cd openbox-evolved-3.7.3
```

### 2. Gerar pacote local

```bash
./packaging/arch/build-local-package.sh
```

O script cria um source tarball local, copia o `PKGBUILD` para `packaging/arch/build/` e executa `makepkg -sf`.

### 3. Instalar o pacote

```bash
sudo pacman -U packaging/arch/build/openbox-evolved-3.7.3-1-x86_64.pkg.tar.zst
```

O pacote declara:

```text
provides=('openbox')
conflicts=('openbox')
```

Portanto, ele substitui uma instalação padrão de `openbox` no sistema.

---

## Build manual

Use o build manual quando não quiser gerar pacote Arch ou quando estiver adaptando para outra distribuição.

```bash
./bootstrap
./configure \
  --prefix=/usr \
  --sysconfdir=/etc \
  --libexecdir=/usr/lib/openbox \
  --enable-startup-notification \
  --enable-xcursor \
  --enable-imlib2 \
  --enable-librsvg
make
sudo make install
```

Para desinstalar um build manual:

```bash
sudo make uninstall
```

Atenção: o fluxo preferido para Arch Linux é o pacote local com `makepkg`, pois ele mantém os arquivos rastreados pelo `pacman`.

---

## Pós-instalação

Depois de instalar, aplique os defaults no usuário atual:

```bash
openbox-evolved-setup
```

Esse comando instala arquivos em:

```text
~/.config/openbox/
```

Arquivos existentes são preservados com sufixo de backup:

```text
.bak-YYYYMMDD-HHMMSS
```

Em seguida, reconfigure a sessão:

```bash
openbox --reconfigure
```

Ou reinicie o Openbox:

```bash
openbox --replace
```

Para diagnóstico pós-instalação:

```bash
openbox-evolved-doctor
```

---

## Atalhos padrão

| Atalho | Ação |
|---|---|
| `Super+Enter` | Abrir terminal via `openbox-evolved-run terminal` |
| `Super+R` | Abrir launcher via `openbox-evolved-run launcher` |
| `Super+B` | Abrir navegador |
| `Super+F` | Abrir gerenciador de arquivos |
| `Print` | Tirar screenshot com `maim` ou `scrot` |
| `Super+Space` | Abrir menu raiz |
| `Super+Left` | Mover/redimensionar janela para metade esquerda |
| `Super+Right` | Mover/redimensionar janela para metade direita |
| `Super+Up` | Maximizar janela |
| `Super+Down` | Desmaximizar janela |
| `Alt+Tab` | Próxima janela com popup em modo de ícones |
| `Alt+Shift+Tab` | Janela anterior com popup em modo de ícones |
| `Ctrl+Alt+Tab` | Alternar janelas em modo lista, incluindo painéis/desktops |
| `Ctrl+Alt+Left/Right/Up/Down` | Navegar entre desktops |
| `Shift+Alt+Left/Right/Up/Down` | Enviar janela para outro desktop |
| `Super+F1` a `Super+F4` | Ir para desktops 1 a 4 |
| `Super+D` | Mostrar/ocultar desktop |
| `Alt+F4` | Fechar janela |
| `Alt+Space` | Abrir menu da janela |
| `Ctrl+Alt+R` | Reconfigurar Openbox |
| `Ctrl+Alt+Q` | Sair do Openbox |

Os atalhos ficam em:

```text
/etc/xdg/openbox/rc.xml
~/.config/openbox/rc.xml
```

---

## Helpers incluídos

### `openbox-evolved-run`

Centraliza comandos usados pelo `rc.xml` e pelo `menu.xml`, com fallbacks modernos.

Uso:

```bash
openbox-evolved-run terminal
openbox-evolved-run launcher
openbox-evolved-run browser
openbox-evolved-run files
openbox-evolved-run screenshot
```

Fallbacks atuais:

| Comando | Fallbacks |
|---|---|
| `terminal` | `alacritty`, `kitty`, `foot`, `xfce4-terminal`, `xterm` |
| `launcher` | `rofi -show drun`, `bemenu-run`, `dmenu_run`, `gmrun` |
| `browser` | `xdg-open`, `firefox`, `chromium`, `brave`, `qutebrowser` |
| `files` | `xdg-open`, `thunar`, `pcmanfm`, `nemo`, `dolphin` |
| `screenshot` | `maim`, `scrot` |

Screenshots são salvos em:

```text
$XDG_PICTURES_DIR/Screenshots
```

Se `XDG_PICTURES_DIR` não estiver definido, o fallback é:

```text
~/Pictures/Screenshots
```

### `openbox-evolved-setup`

Instala defaults por usuário:

```bash
openbox-evolved-setup
```

Copia, quando disponíveis:

- `rc.xml`
- `menu.xml`
- `environment`
- `autostart`
- `picom.conf`

Para customizar paths em instalações não padrão:

```bash
OPENBOX_EVOLVED_PREFIX=/usr \
OPENBOX_EVOLVED_SYSCONF=/etc/xdg/openbox \
OPENBOX_EVOLVED_SHARE=/usr/share/openbox-evolved \
openbox-evolved-setup
```

### `openbox-evolved-doctor`

Executa checagens básicas do ambiente:

```bash
openbox-evolved-doctor
```

Ele verifica, entre outros pontos:

- presença de `openbox`;
- presença de `obxprop`;
- presença de `openbox-evolved-run`;
- presença de `python3`;
- disponibilidade de terminal, launcher, screenshot e compositor;
- disponibilidade de `python-pyxdg`;
- existência de perfil `picom`;
- validade de XMLs do usuário em `~/.config/openbox/`.

---

## Temas

Tema padrão:

```text
easy-modern
```

O bundle inclui 45 temas em `themes/`. Alguns destaques:

- `easy-modern`
- `OB-Catppuccin-Mocha`
- `OB-Catppuccin-Frappe`
- `OB-Catppuccin-Macchiato`
- `OB-Dracula`
- `OB-Dracula-Pink`
- `OB-Arc`
- `OB-Arc-Dark`
- `OB-Adapta`
- `OB-Cyberpunk`
- `OB-Everforest-Dark`
- `Numix-Clone`
- `Arc-Clone`

Para trocar o tema manualmente, edite:

```text
~/.config/openbox/rc.xml
```

Altere:

```xml
<theme>
  <name>easy-modern</name>
</theme>
```

Depois rode:

```bash
openbox --reconfigure
```

Também é possível usar `obconf` quando instalado.

---

## Configuração

### Arquivos principais

| Arquivo | Finalidade |
|---|---|
| `data/rc.xml` | Configuração padrão do Openbox Evolved |
| `data/menu.xml` | Menu raiz padrão |
| `data/environment` | Ambiente padrão da sessão |
| `data/autostart/openbox-autostart.in` | Bootstrap de autostart da sessão |
| `data/autostart/openbox-xdg-autostart` | Executor XDG autostart em Python 3 |
| `extras/picom/openbox-evolved.conf` | Perfil recomendado para `picom` |

Após instalação, os equivalentes de usuário ficam em:

```text
~/.config/openbox/rc.xml
~/.config/openbox/menu.xml
~/.config/openbox/environment
~/.config/openbox/autostart
~/.config/openbox/picom.conf
```

### Opções novas ou destacadas em `rc.xml`

```xml
<theme>
  <name>easy-modern</name>
  <animateIconify>yes</animateIconify>
  <animateWindowSwitch>yes</animateWindowSwitch>
  <windowSwitchAnimationMs>140</windowSwitchAnimationMs>
  <windowListIconSize>56</windowListIconSize>
</theme>
```

Detalhes:

| Opção | Efeito |
|---|---|
| `animateIconify` | Ativa/desativa animação ao minimizar/restaurar |
| `animateWindowSwitch` | Ativa/desativa animação do popup de troca de janela |
| `windowSwitchAnimationMs` | Duração da animação do popup, com limite interno de 0 a 300 ms |
| `windowListIconSize` | Tamanho dos ícones no popup, com limite interno de 16 a 96 px |

### Desativar animações por variável de ambiente

Sem editar XML:

```bash
OPENBOX_DISABLE_ANIMATIONS=1 openbox --replace
```

O código também aceita:

```bash
OB_DISABLE_ANIMATIONS=1 openbox --replace
```

### Desativar XDG autostart

```bash
OPENBOX_SKIP_XDG_AUTOSTART=1 openbox --replace
```

Valores aceitos para desativar:

```text
1, yes, true, TRUE, on, ON
```

### Cor de fundo padrão

O autostart tenta aplicar uma cor de fundo se houver `hsetroot`, `esetroot` ou `xsetroot`.

Padrão:

```text
#1e1e2e
```

Customização:

```bash
OPENBOX_BACKGROUND_COLOR='#11111b' openbox --replace
```

### Picom

O perfil recomendado fica em:

```text
extras/picom/openbox-evolved.conf
```

Após instalação por pacote, também fica disponível em:

```text
/usr/share/openbox-evolved/picom/openbox-evolved.conf
```

Depois de rodar `openbox-evolved-setup`, o perfil é copiado para:

```text
~/.config/openbox/picom.conf
```

Para testar manualmente:

```bash
picom --config ~/.config/openbox/picom.conf
```

---

## Validação e testes

### Validação rápida do bundle

```bash
PYTHON=/usr/bin/python3 scripts/validate-bundle.sh
```

Essa validação checa:

- presença de arquivos obrigatórios;
- sintaxe Python de scripts relevantes;
- parsing XML de `rc.xml`, `menu.xml`, `rc.xsd` e `menu.xsd`;
- sintaxe POSIX shell de scripts principais.

Saída esperada:

```text
xml ok: data/rc.xml
xml ok: data/menu.xml
xml ok: data/rc.xsd
xml ok: data/menu.xsd
Openbox Evolved bundle validation passed.
```

### Testes e utilitários herdados

O repositório preserva testes/utilitários da base Openbox em diretórios como:

```text
tests/
obt/tests/
obrender/test.c
```

A validação rápida não substitui um build completo com `makepkg` ou `make`.

---

## Estrutura do projeto

```text
.
├── openbox/                 # Window manager principal
├── obrender/                # Biblioteca de renderização do Openbox
├── obt/                     # Biblioteca utilitária Openbox Toolkit
├── data/                    # rc.xml, menu.xml, autostart, XSession e assets
├── themes/                  # Árvore de temas instalável
├── tools/                   # obxprop e helpers openbox-evolved-*
├── extras/picom/            # Perfil recomendado do picom
├── packaging/arch/          # PKGBUILD e script de pacote local
├── scripts/                 # Validação do bundle
├── tests/                   # Testes/fixtures herdados do Openbox
├── doc/                     # Manpages e documentação SGML
├── po/                      # Traduções
├── Makefile.am              # Build Autotools principal
├── configure.ac             # Configuração Autoconf
├── CHANGELOG-OPENBOX-EVOLVED.md
├── BUILD-FIXES.md
└── CORRECAO-BUNDLE-2026-04-27.md
```

---

## Troubleshooting

### `openbox-evolved-doctor` alerta que `python-pyxdg` está ausente

Instale o pacote opcional:

```bash
sudo pacman -S python-pyxdg
```

Sem ele, o XDG autostart pode ficar limitado.

### `Super+Enter` não abre terminal

Instale um dos terminais suportados:

```bash
sudo pacman -S alacritty
```

Alternativas reconhecidas pelo helper:

```text
kitty, foot, xfce4-terminal, xterm
```

### `Super+R` não abre launcher

Instale `rofi` ou outro fallback:

```bash
sudo pacman -S rofi
```

Fallbacks reconhecidos:

```text
bemenu-run, dmenu_run, gmrun
```

### `Print` não salva screenshot

Instale `maim` ou `scrot`:

```bash
sudo pacman -S maim
```

Verifique também se o diretório de destino existe ou se `xdg-user-dirs` está configurado.

### Não vejo sombras, transparência ou cantos arredondados

Openbox não é compositor. Instale e rode `picom`:

```bash
sudo pacman -S picom
picom --config ~/.config/openbox/picom.conf
```

### Quero desativar todas as animações rapidamente

```bash
OPENBOX_DISABLE_ANIMATIONS=1 openbox --replace
```

### O build falha com arquivos ausentes no pacote Arch

Verifique se você está usando o bundle completo `3.7.3` corrigido. Arquivos obrigatórios incluem:

```text
tools/obxprop/obxprop.c
tools/themeupdate/themeupdate.py
tools/openbox-evolved-doctor
tools/openbox-evolved-run
tools/openbox-evolved-setup
themes/easy-modern/openbox-3/themerc
```

Rode:

```bash
scripts/validate-bundle.sh
```

### O pacote substitui o Openbox original?

Sim. O `PKGBUILD` usa:

```bash
provides=('openbox')
conflicts=('openbox')
```

Isso é intencional para permitir que o pacote atue como substituto local do Openbox.

---

## Contribuição

Antes de abrir um pull request ou publicar uma nova revisão:

1. Rode a validação rápida:

   ```bash
   PYTHON=/usr/bin/python3 scripts/validate-bundle.sh
   ```

2. Faça build limpo no Arch:

   ```bash
   ./packaging/arch/build-local-package.sh
   ```

3. Teste a instalação em uma sessão X11.

4. Atualize a documentação quando alterar:

   - atalhos em `data/rc.xml`;
   - menu em `data/menu.xml`;
   - helpers em `tools/`;
   - dependências em `packaging/arch/PKGBUILD`;
   - temas em `themes/`;
   - comportamento de build em `Makefile.am` ou `configure.ac`.

5. Registre mudanças relevantes em:

   ```text
   CHANGELOG-OPENBOX-EVOLVED.md
   ```

---

## Licença

Este projeto preserva a licença da base Openbox:

```text
GNU General Public License, version 2 or later
```

Veja [`COPYING`](COPYING) para o texto completo da licença.

---

## Créditos

Openbox foi originalmente desenvolvido por Dana Jansens, Mikael Magnusson e contribuidores listados em [`AUTHORS`](AUTHORS).

Openbox Evolved mantém essa base e adiciona uma camada local de modernização, empacotamento, temas, helpers e correções para ambientes Linux/X11 atuais.
