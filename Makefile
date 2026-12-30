# dwell: dwm, dmenu, sbar and the menus. As you: make && make scripts. As root: make install.
BIN = ${HOME}/.local/bin
SHARE = ${HOME}/.local/share

all:
	cd dwm && ${MAKE}
	cd dmenu && ${MAKE}

install:
	cd dwm && ${MAKE} install
	cd dmenu && ${MAKE} install

# a file of yours that differs is kept and named; make scripts FORCE=1 replaces it
scripts:
	@cd bin && find . -type f | while read -r f; do \
		if [ -e "${BIN}/$$f" ] && ! cmp -s "$$f" "${BIN}/$$f" && [ -z "${FORCE}" ]; then \
			echo "kept yours: ${BIN}/$${f#./}"; continue; fi; \
		mkdir -p "${BIN}/$${f%/*}" && cp -p "$$f" "${BIN}/$$f"; done
	@mkdir -p ${SHARE}/dwell
	@cp share/emoji.txt ${SHARE}/dwell/emoji.txt
	@[ ! -f dwm/config.h ] || cp dwm/config.h ${SHARE}/dwell/config.h

uninstall:
	cd dwm && ${MAKE} uninstall
	cd dmenu && ${MAKE} uninstall

clean:
	cd dwm && ${MAKE} clean
	cd dmenu && ${MAKE} clean

.PHONY: all install scripts uninstall clean
