CXX = clang++
CXXFLAGS = -std=c++17 -I include -I glad/include -I /opt/homebrew/opt/glfw/include
LDFLAGS = -L /opt/homebrew/opt/glfw/lib -lglfw -framework OpenGL
GLAD = glad/src/glad.c

TARGET = tema1

all: $(TARGET)

$(TARGET): tema1.cpp $(GLAD)
	$(CXX) $(CXXFLAGS) tema1.cpp $(GLAD) $(LDFLAGS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
