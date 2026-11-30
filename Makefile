BUILD := build
APP := $(BUILD)/biblioteca_demo

.PHONY: all roda verifica limpa


all:
	cmake -S . -B $(BUILD)
	cmake --build $(BUILD)


roda: all
	./$(APP)



verifica:
	cmake -S . -B $(BUILD)
	cmake --build $(BUILD) --clean-first
	./$(APP) > $(BUILD)/saida.txt
	@test "$$(tail -n 1 $(BUILD)/saida.txt)" = "vivos=0" && echo "verifica: OK - a ultima linha e vivos=0" || (echo "verifica: FALHOU - a ultima linha nao e vivos=0" && exit 1)



limpa:
	rm -rf $(BUILD)
