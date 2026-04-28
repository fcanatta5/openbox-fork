# Correção do bundle Openbox Evolved 3.7.3

Data: 2026-04-27

## Problemas corrigidos

1. O bundle declarava `tools/obxprop/obxprop.c` no `Makefile.am`, mas o arquivo não existia no pacote. Isso quebrava o build com:

```text
make[1]: *** No rule to make target 'tools/obxprop/obxprop.c', needed by 'tools/obxprop/obxprop-obxprop.o'.  Stop.
```

2. A árvore `tools/` também estava ausente, embora `Makefile.am`, `rc.xml`, `menu.xml` e `scripts/validate-bundle.sh` dependessem dela.

3. O tema solicitado `easy-modern` não estava integrado ao fluxo padrão de tema.

## Arquivos restaurados/adicionados

- `tools/obxprop/obxprop.c`
- `tools/themeupdate/themeupdate.py`
- `tools/openbox-evolved-run`
- `tools/openbox-evolved-setup`
- `tools/openbox-evolved-doctor`
- `themes/easy-modern/openbox-3/themerc`
- `CORRECAO-BUNDLE-2026-04-27.md`

## Integração do tema easy-modern

- `Makefile.am`: `theme = easy-modern`
- `data/rc.xml`: `<name>easy-modern</name>`
- `data/menu.xml`: `easy-modern` adicionado na lista de temas recomendados
- `themes/easy-modern/openbox-3/themerc`: tema completo incluído no pacote

## Validação executada

```bash
PYTHON=/usr/bin/python3 scripts/validate-bundle.sh
```

Resultado:

```text
xml ok: data/rc.xml
xml ok: data/menu.xml
xml ok: data/rc.xsd
xml ok: data/menu.xsd
Openbox Evolved bundle validation passed.
```

Também foi executada uma checagem de sintaxe C em `tools/obxprop/obxprop.c` com stubs locais de GLib, porque o ambiente de preparação não tem o pacote de desenvolvimento GLib completo instalado via `pkg-config`.

## Build recomendado no Arch Linux

```bash
cd openbox-evolved-3.7.3
./packaging/arch/build-local-package.sh
sudo pacman -U packaging/arch/build/openbox-evolved-3.7.3-1-x86_64.pkg.tar.zst
openbox-evolved-setup
openbox-evolved-doctor
```
