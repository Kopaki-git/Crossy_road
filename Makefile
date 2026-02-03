CC = clang
#-Wno-newline-eof = enleve avertissement : manque retour à la ligne

#Déterminer le système d'exploitation
OS := $(shell uname)

ifeq ($(OS), Darwin)	# Configuration pour MacOS
	SDL_FLAGS = $(shell sdl2-config --cflags)
	SDL_LDFLAGS = $(shell sdl2-config --libs)
else					# Configuration pour Linux
	SDL_FLAGS = -I/usr/include/SDL2
	SDL_LDFLAGS = -L/usr/lib -lSDL2 -lSDL2_image -lSDL2_ttf
endif

CFLAGS += $(SDL_FLAGS) -I/opt/homebrew/include
LDFLAGS = $(SDL_LDFLAGS) -L/opt/homebrew/lib -lSDL2_image -lSDL2 -lSDL2_ttf -lncurses

all: test_map sdl_display terminal_display terminal_display_bis

#Fichiers pour les TEST
test_map: tests/test_map.o modules/components/map.o modules/components/components.o settings/settings.o modules/ai/ai.o modules/tools/hitboxManager.o  
	$(CC) $(CFLAGS) -o test_map tests/test_map.o modules/components/map.o modules/components/components.o settings/settings.o modules/ai/ai.o modules/tools/hitboxManager.o

test_hitbox: tests/test_hitbox.o modules/tools/hitboxManager.o modules/components/components.o settings/settings.o
	$(CC) $(CFLAGS) -o test_hitbox tests/test_hitbox.o modules/tools/hitboxManager.o modules/components/components.o settings/settings.o

test: test_map test_hitbox
	./test_map
	./test_hitbox

#Modules display
sdl_display: modules/display/sdl_display.o settings/settings.o modules/components/map.o modules/components/components.o modules/tools/hitboxManager.o modules/sdl/texture_defs.o modules/sdl/renderTextures.o modules/sdl/sdl_ressources.o modules/ai/ai.o
	$(CC) $(CFLAGS) -o sdl_display modules/display/sdl_display.o  modules/tools/hitboxManager.o settings/settings.o modules/components/components.o modules/components/map.o modules/sdl/texture_defs.o modules/sdl/renderTextures.o modules/sdl/sdl_ressources.o modules/ai/ai.o $(LDFLAGS)

terminal_display: modules/display/terminal_display.o settings/settings.o modules/components/map.o modules/components/components.o modules/terminal/display.o
	$(CC) $(CFLAGS) -o terminal_display modules/display/terminal_display.o settings/settings.o modules/components/components.o modules/components/map.o modules/terminal/display.o -lncurses 
#-lncurses = pour la gestion de l'affichage terminal

terminal_display_bis: modules/display/terminalbis.o settings/settings.o modules/components/map.o modules/components/components.o modules/tools/hitboxManager.o
	$(CC) $(CFLAGS) -o terminal_display_bis modules/display/terminalbis.o settings/settings.o modules/components/components.o modules/components/map.o modules/tools/hitboxManager.o -lncurses 

run_sdl: sdl_display
	./sdl_display

run_terminal_bis: terminal_display_bis
ifeq ($(OS), Darwin)
	osascript -e 'tell application "Terminal" to do script "cd $(shell pwd) && ./terminal_display_bis"' \
              -e 'tell application "Terminal" to set bounds of front window to {100, 100, 460, 476}'
endif

run_terminal: terminal_display
ifeq ($(OS), Darwin) # macOS
	osascript -e 'tell application "Terminal" to do script "cd $(shell pwd) && ./terminal_display"' \
			  -e 'tell application "Terminal" to set bounds of front window to {100, 100, 460, 476}'
else ifeq ($(OS), Linux) # Linux
	if [ "$(shell grep -i microsoft /proc/version)" ]; then \
		echo "Running on WSL. Please open ./terminal_display manually."; \
	else \
		gnome-terminal --geometry=50x24 -- bash -c "cd $(shell pwd) && ./terminal_display; exec bash"; \
	fi
else
	@echo "Unsupported operating system. Please run ./terminal_display manually."
endif

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f main test_map sdl_display test_hitbox terminal_display terminal_display_bis
	find . -name "*.o" -exec rm {} \;