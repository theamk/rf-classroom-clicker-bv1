# Generates the print-ready STL and the renders shown in README.md.
# Run `make` after changing a .scad file, and commit the results.
#
# Requires OpenSCAD (tested with 2019.05).

OPENSCAD ?= openscad
NAME = teacher-station-r1
SRC = $(NAME).scad

RENDER_OPTS = -D 'MODE="assembly"' --preview --colorscheme=Tomorrow --imgsize=1200,1200 --viewall --autocenter
# --camera=translate_x,y,z,rot_x,y,z,distance (distance is overridden by --viewall)
CAMERA_FRONT = 0,0,0,0,0,0,0
CAMERA_FRONT_ISO = 0,0,0,50,0,20,0
CAMERA_INSIDE = 0,0,0,205,0,200,0

RENDERS = renders/$(NAME)-front.png renders/$(NAME)-front-iso.png renders/$(NAME)-inside.png

all: $(NAME).stl $(RENDERS)

$(NAME).stl: $(SRC)
	$(OPENSCAD) -D 'MODE="print"' -o $@ $<

renders:
	mkdir -p $@

renders/$(NAME)-front.png: $(SRC) Makefile | renders
	$(OPENSCAD) $(RENDER_OPTS) --projection=o --camera=$(CAMERA_FRONT) -o $@ $<

renders/$(NAME)-front-iso.png: $(SRC) Makefile | renders
	$(OPENSCAD) $(RENDER_OPTS) --camera=$(CAMERA_FRONT_ISO) -o $@ $<

renders/$(NAME)-inside.png: $(SRC) Makefile | renders
	$(OPENSCAD) $(RENDER_OPTS) --camera=$(CAMERA_INSIDE) -o $@ $<

clean:
	rm -f $(NAME).stl $(RENDERS)

.PHONY: all clean
