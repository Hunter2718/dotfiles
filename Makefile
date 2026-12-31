RICE = dwl

.PHONY: install

install:
	@set -eu; \
	rice="$(RICE)"; \
	case "$$rice" in ''|.|..|*/*) echo "Invalid rice name" >&2; exit 1;; esac; \
	src=$$(cd "$$rice" && pwd -P); \
	dst="$${XDG_CONFIG_HOME:-$$HOME/.config}/$$rice"; \
	mkdir -p "$${dst%/*}"; \
	if [ -L "$$dst" ] && [ "$$(cd "$$dst" 2>/dev/null && pwd -P)" = "$$src" ]; then \
		printf 'Already linked: %s\n' "$$dst"; \
	elif [ -e "$$dst" ] || [ -L "$$dst" ]; then \
		printf 'Refusing to overwrite: %s\n' "$$dst" >&2; exit 1; \
	else \
		ln -s "$$src" "$$dst"; \
		printf 'Linked: %s -> %s\n' "$$dst" "$$src"; \
	fi
