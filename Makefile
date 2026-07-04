ifeq ($(strip $(PVSNESLIB_HOME)),)
$(error "Please create an environment variable PVSNESLIB_HOME by following this guide: https://github.com/alekmaul/pvsneslib/wiki/Installation")
endif

HIROM = 1
FASTROM = 1

include ${PVSNESLIB_HOME}/devkitsnes/snes_rules

.PHONY: bitmaps all

#---------------------------------------------------------------------------------
# ROMNAME is used in snes_rules file
export ROMNAME := OffSetPerTile

all: bitmaps $(ROMNAME).sfc

clean: cleanBuildRes cleanRom cleanGfx cleanImages

cleanImages:
	@echo "Cleaning generated image files..."
	-bash -O globstar -c "rm -f res/gfx/**/*.{pic,chr,nmt,pal,map,clm,inc,as} res/gfx/**/*.*16 >/dev/null 2>&1"


pvsneslibmode0.pic: res/gfx/bgs/pvsneslibmode0.bmp
	@echo convert bmp ... $(notdir $@)
	$(GFXCONV) -s 8 -o 32 -u 4 -e 0 -p -m -t bmp -i $<

pvsneslibmode1.pic: res/gfx/bgs/pvsneslibmode1.png
	@echo convert bmp ... $(notdir $@)
	$(GFXCONV) -s 8 -o 16 -u 16 -e 2 -p -m -i $<

pvsneslibmode3.pic: res/gfx/bgs/pvsneslibmode3.bmp
	@echo convert bmp ... $(notdir $@)
	$(GFXCONV) -s 8 -o 256 -u 256 -e 0 -p -m -t bmp -i $<

pvsneslibmode5.pic: res/gfx/bgs/pvsneslibmode5.png
	@echo convert bmp ... $(notdir $@)
	$(GFXCONV) -i $< -m -u 16 -M 5

pvsneslibfont.pic: res/gfx/bgs/pvsneslibfont.bmp
	@echo convert font with no tile reduction ... $(notdir $@)
	$(GFXCONV) -s 8 -o 4 -u 4 -e 0 -g -p -t bmp -i $<

pvsneslibfontbg2.pic: res/gfx/bgs/pvsneslibfontbg2.png
	@echo convert font with no tile reduction ... $(notdir $@)
	$(GFXCONV) -s 8 -o 16 -u 16 -p -e 0 -i $<

pvsneslibfontm5.pic: res/gfx/bgs/pvsneslibfontm5.bmp
	@echo convert font with no tile reduction ... $(notdir $@)
	$(GFXCONV) -s 8 -o 4 -u 4 -e 0 -M 5 -g -p -t bmp -i $<

bitmaps : pvsneslibmode0.pic pvsneslibmode1.pic pvsneslibmode3.pic pvsneslibmode5.pic \
			pvsneslibfont.pic pvsneslibfontbg2.pic pvsneslibfontm5.pic

