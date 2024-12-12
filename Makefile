CXX := g++
CPPFLAGS := -std=c++11 -g -O

SRCDIR := ./src
OBJDIR := ./obj
BINDIR := .

SOURCE := $(wildcard $(SRCDIR)/*.cpp)
OBJECT := $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SOURCE))
TARGET := $(BINDIR)/main

all: clean $(TARGET)

debug: CPPFLAGS += -DDEBUG
debug: all

$(TARGET): $(OBJECT)
	@mkdir -p $(BINDIR)
	$(CXX) $(CPPFLAGS) $^ -o $@ $(LIBS) $(DEBUG)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(OBJDIR)
	$(CXX) $(CPPFLAGS) -c $< -o $@ $(LIBS) $(DEBUG)

clean:
#    @mkdir -p ./output
	rm -rf $(OBJDIR) $(TARGET)
#    rm -f ./output/*.bmp

.PHONY: all clean
