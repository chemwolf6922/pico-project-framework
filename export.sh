_pico_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P) || return 1
export PICO_SDK_PATH="$_pico_root/pico-sdk"
export PICO_EXAMPLES_PATH="$_pico_root/pico-examples"
export PICO_EXTRAS_PATH="$_pico_root/pico-extras"
export PICO_FREERTOS_PATH="$_pico_root/pico-freertos"
export FREERTOS_KERNEL_PATH="$PICO_FREERTOS_PATH/FreeRTOS-Kernel"
export PICO_PROJECTS_PATH="$_pico_root/projects"
unset _pico_root

pico-new() {
	if [[ $# != 1 && ( $# != 3 || $2 != --template ) ]] || [[ ! ${1-} =~ ^[[:alnum:]_][[:alnum:]_.-]*$ ]]; then
		echo 'Usage: pico-new NAME [--template bare|freertos|tev]' >&2
		return 2
	fi

	local template
	case "${3-bare}" in
		bare)     template=example ;;
		freertos) template=example_freertos ;;
		tev)      template=example_tev ;;
		*) echo "Unknown template: $3" >&2; return 2 ;;
	esac

	local src="$PICO_PROJECTS_PATH/$template" dest="$PICO_PROJECTS_PATH/$1"
	mkdir -- "$dest" || return 1
	cp -a -- "$src"/{.gitignore,CMakeLists.txt,main.c,pico_sdk_import.cmake} "$dest" || return 1
	if [[ $template == example_tev ]]; then
		cp -a -- "$src/tev_irq_injector" "$dest" || return 1
		ln -s ../example_tev/tev "$dest/tev" || return 1
	fi
	printf 'Created %s\n' "$dest"
}