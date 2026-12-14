# This Makefile is meant to be used only in development environments.

.DEFAULT_GOAL := _bruh

TARGET = app
VITA_TROPHY_ID = FNAF00001
VITA_APP_ID = VITAFNAF1

_bruh:
	@echo "You didn't read the README, did you?"

co: c
	@cmake -E remove_directory out && echo "[INFO]: Removed out directory."

c:
	@cmake -E remove vgcore.*
	@cmake -E remove_directory platform/vita/sce_sys/trophy && echo "[INFO]: Removed Vita trophies."
	@cmake -E remove_directory build && echo "[INFO]: Removed build directory."
	@cmake -E remove_directory .cache && echo "[INFO]: Removed .cache directory."

bud:
	@cmake -B build -S . --preset unix-debug
	@cmake --build build -j$${nproc}
	@cmake --install build --prefix out

bur:
	@cmake -B build -S . --preset unix-release
	@cmake --build build -j$${nproc}
	@cmake --install build --prefix out

buwd:
	@cmake -B build -S . --preset unix-workflow-debug
	@cmake --build build -j$${nproc}
	@cmake --install build --prefix out

buwr:
	@cmake -B build -S . --preset unix-workflow-release
	@cmake --build build -j$${nproc}
	@cmake --install build --prefix out

bwd:
	@cmake -B build -S . --preset windows-debug
	@cmake --build build --config Debug -j $(shell powershell -Command "[Environment]::ProcessorCount")
	@cmake --install build --prefix out

bwr:
	@cmake -B build -S . --preset windows-release
	@cmake --build build --config Release -j $(shell powershell -Command "[Environment]::ProcessorCount")
	@cmake --install build --prefix out

bvt:
	@python3 ./platform/vita/trophies/build_trophies.py \
		./platform/vita/trophies/list.csv \
		./platform/vita/trophies \
		FNAF00001 \
		./platform/vita/sce_sys/trophy/FNAF00001_00/TROPHY.TRP \
		"Five Nights at Freddy's" \
		"Trophies for Five Nights at Freddy's."

bvd: bvt
	@cmake -B build -S . --preset vita-debug
	@cmake --build build -j$${nproc}
	@cmake -E copy ./build/app.vpk ./out/vpk/app.vpk

bvr: bvt
	@cmake -B build -S . --preset vita-release
	@cmake --build build -j$${nproc}
	@cmake -E copy ./build/app.vpk ./out/vpk/app.vpk

bbd:
	@emcmake cmake -B build -S . --preset web-debug
	@cmake --build build -j$${nproc}
	@cmake --install build --prefix out

bbr:
	@emcmake cmake -B build -S . --preset web-release
	@cmake --build build -j$${nproc}
	@cmake --install build --prefix out

bbwd:
	@emcmake cmake -B build -S . --preset web-debug
	@cmake --build build -j$${nproc}
	@sudo cmake --install build --prefix out

bbwr:
	@emcmake cmake -B build -S . --preset web-release
	@cmake --build build -j$${nproc}
	@sudo cmake --install build --prefix out

r:
	@./out/bin/${TARGET}

rv:
	@vita3k ./out/vpk/${TARGET}.vpk

rb:
	@cd out/web/ && emrun --browser firefox index.html

sv:
	@curl -T ./out/vpk/${TARGET}.vpk ftp://$(VITA_ADDR):1337/ux0:/VPK/${TARGET}.vpk

sve:
	@curl -T ./build/${TARGET}.self.out ftp://$(VITA_ADDR):1337/ux0:/app/${VITA_APP_ID}/eboot.bin

svt:
	@curl --ftp-create-dirs -T ./platform/vita/sce_sys/trophy/${VITA_TROPHY_ID}_00/TROPHY.TRP ftp://$(VITA_ADDR):1337/ux0:/app/${VITA_APP_ID}/sce_sys/trophy/${VITA_TROPHY_ID}_00/TROPHY.TRP

lv:
	@nc -kl 9997

du:
	@renderdoccmd capture ./out/bin/${TARGET}

f:
	@echo "[INFO] Starting formatting..."
	@find . -path ./build -prune -o \( -name "*.cpp" -o -name "*.hpp" -o -name "*.h" \) -print0 | xargs -0 -I{} sh -c 'echo "{}"; clang-format -i --style=file "{}"'
	@echo "[INFO] Ended formatting."

lc:
	@echo "[INFO] NexGL line count:"
	@cd lib/nexgl && find . -type f \( -name "*.cpp" -o -name "*.hpp" \) ! -path "*/lib/*" ! -path "*/build/*" -exec wc -l {} + | sort -nr | tee
	@echo "[INFO] App line count:"
	@find . -type f \( -name "*.cpp" -o -name "*.hpp" \) ! -path "*/lib/*" ! -path "*/build/*" -exec wc -l {} + | sort -nr | tee
