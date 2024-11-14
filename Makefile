CXX := g++
CPPFLAGS := -std=c++11 -g
# OPENCV :=  $(shell pkg-config opencv4 --cflags --libs)
# LIBS := $(OPENCV)

SRCDIR := ./src
OBJDIR := ./obj
BINDIR := .

SOURCE := $(wildcard $(SRCDIR)/*.cpp)
OBJECT := $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SOURCE))
TARGET := $(BINDIR)/main

all: clean $(TARGET)

$(TARGET): $(OBJECT)
	@mkdir -p $(BINDIR)
	$(CXX) $(CPPFLAGS) $^ -o $@ $(LIBS)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(OBJDIR)
	$(CXX) $(CPPFLAGS) -c $< -o $@ $(LIBS)

clean:
#    @mkdir -p ./output
	rm -rf $(OBJDIR) $(TARGET)
#    rm -f ./output/*.bmp

.PHONY: all clean
