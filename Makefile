CXXFLAGS ?= -O2
CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iinclude

BUILD := build
CORE := collision game obstacles run ui
CORE_OBJECTS := $(addprefix $(BUILD)/,$(addsuffix .o,$(CORE)))
APP_SOURCES := $(filter-out $(addprefix src/,$(addsuffix .cpp,$(CORE))),$(wildcard src/*.cpp))
APP_OBJECTS := $(patsubst src/%.cpp,$(BUILD)/%.o,$(APP_SOURCES))
OPENGL_LIBS ?= -lfreeglut -lopengl32 -lglu32 -lm
ifeq ($(OS),Windows_NT)
APP_LIBS += -lwinmm
endif

.PHONY: all test demo app clean
all: $(BUILD)/neon_tests.exe

test: all
	./$(BUILD)/neon_tests.exe

demo: $(BUILD)/NeonRushDemo.exe
	./$(BUILD)/NeonRushDemo.exe

$(BUILD)/NeonRushDemo.exe: $(CORE_OBJECTS) $(BUILD)/terminal_demo.o
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o "$@"

$(BUILD)/terminal_demo.o: tests/terminal_demo.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c "$<" -o "$@"

app:
ifeq ($(wildcard src/main.cpp),)
	@echo "Fase 0: src/main.cpp deve ser implementado pelo grupo." >&2
	@exit 1
else
app: $(BUILD)/NeonRush.exe

$(BUILD)/NeonRush.exe: $(CORE_OBJECTS) $(APP_OBJECTS)
	$(CXX) $(LDFLAGS) $^ $(OPENGL_LIBS) $(APP_LIBS) $(LDLIBS) -o "$@"
endif

$(BUILD)/neon_tests.exe: $(CORE_OBJECTS) $(BUILD)/test_core.o
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o "$@"

$(BUILD)/%.o: src/%.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD)/test_core.o: tests/test_core.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD):
	mkdir -p "$@"

clean:
	rm -f $(BUILD)/*.o $(BUILD)/*.d $(BUILD)/neon_tests.exe $(BUILD)/NeonRush.exe $(BUILD)/NeonRushDemo.exe

-include $(wildcard $(BUILD)/*.d)
