# Changelog local

## 3.7.3 - Openbox Evolved Senior Refactor

### Added
- Helper `openbox-evolved-run` para centralizar fallbacks modernos de terminal, launcher, navegador, arquivos, screenshot, lock, compositor e reconfigure.
- Helper `openbox-evolved-setup` para instalar defaults em `~/.config/openbox` com backup automático.
- Perfil `extras/picom/openbox-evolved.conf`, também instalado em `/usr/share/openbox-evolved/picom/`, para sombras, fade, opacidade e cantos arredondados via `picom`.
- Script `scripts/validate-bundle.sh` para validação rápida de Python, XML e shell.

### Changed
- `rc.xml` e `menu.xml` agora usam `openbox-evolved-run`, removendo comandos inline frágeis com cadeias `sh -lc`.
- `openbox-xdg-autostart` agora executa entradas `.desktop` sem shell e expande/filtra field codes (`%i`, `%c`, `%k`, `%u`, `%f` etc.) de forma segura para o contexto de autostart.
- `openbox-session.in` recebeu quoting seguro ao carregar arquivos de ambiente.
- `openbox-evolved-doctor` agora verifica helper, `python-pyxdg`, perfil de picom e comandos opcionais úteis.
- `tools/themeupdate/themeupdate.py` foi portado de Python 2 para Python 3 e corrigiu teste de flags Xft que usava `str.find()` de forma incorreta.

### Fixed
- Corrigido erro de sintaxe Python 3 em `themeupdate.py` (`print l`).
- Corrigida documentação de build que apontava para diretório genérico `openbox` em vez de `openbox-evolved-3.7.2`.
- Removida dependência de shell para execução de `Exec=` no XDG autostart, reduzindo risco com `.desktop` malformado.

## 3.7.2 - Openbox Evolved

### Added
- Helper `openbox-evolved-doctor` para diagnóstico de sessão, XML, compositor e temas.
- Atalhos modernos no `rc.xml` para terminal, launcher, navegador, arquivos, screenshot e tiling básico.
- Opt-out de XDG autostart via `OPENBOX_SKIP_XDG_AUTOSTART=1`.

### Changed
- Portado `openbox-xdg-autostart` de Python 2 para Python 3.
- Reescrito `openbox-autostart.in` com POSIX shell limpo, quoting seguro e fallback de fundo.
- Substituído `menu.xml` legado por menu moderno e enxuto.
- Popup do `Alt+Tab` com easing/slide mais visível, escala inicial em 88%, 140 ms por padrão e ícones de 56 px.
- Animação de iconify/restore usa `g_get_monotonic_time()` em vez de `GTimeVal`/`g_get_current_time()`.
- `PKGBUILD` atualizado para `pkgver=3.7.2`, dependência runtime de `python` e optdepends modernas.

### Removed/cleaned
- Comentários de autostart específicos de GNOME/XFCE antigos.
- Entradas de menu antigas para OpenOffice, Konqueror, Opera, XChat e aplicações de desktop legadas.

## 3.7.1 - Openbox Evolved

### Added
- Animação leve de show/hide para o popup do Alt+Tab.
- Configuração `animateWindowSwitch`.
- Configuração `windowSwitchAnimationMs` com clamp de 0 a 300 ms.
- Alias `grid` para o modo de popup de ícones em `NextWindow`/`PreviousWindow`.
- PKGBUILD e script de build local para Arch Linux.
- README específico do bundle evoluído.

### Changed
- Tema padrão: `OB-Catppuccin-Mocha`.
- `Alt+Tab` padrão usa modo de ícones.
- Popup do Alt+Tab pode ocupar até 60% da largura do monitor primário, em vez de 33%.
- Instalação de temas agora copia dinamicamente toda a pasta `themes/`.

### Removed from default build
- Helpers antigos `gdm-control` e `gnome-panel-control`.
- Entradas/sessões legadas específicas de GNOME/KDE.
- Empacotamento Debian antigo do bundle.

## 3.7.3 bundle completeness refresh

- Restored missing tool sources/scripts required by the build and runtime helpers.
- Added `easy-modern` and made it the default theme in `Makefile.am` and `data/rc.xml`.
