CC = g++
CXXFLAGS = -pedantic -Wall -Wextra -Wcast-align -Wcast-qual -Wctor-dtor-privacy -Wformat=2 -Winit-self -Wlogical-op -Wmissing-declarations -Wmissing-include-dirs -Wnoexcept -Wold-style-cast -Woverloaded-virtual -Wredundant-decls -Wshadow -Wsign-conversion -Wsign-promo -Wstrict-null-sentinel -Wstrict-overflow=5 -Wswitch-default -Wundef -Werror -lpthread

SRC = mypomodoro.cpp mypomodoro-main.cpp
TARGET = mypomodoro
TEST_TARGET = mypomodoro-test
TEST_SRC = mypomodoro-test.cpp


all: $(TARGET)

$(TARGET): $(SRC)
	${CC} -c $? $(CXXFLAGS)
	${CC} -o $@ $? $(CXXFLAGS)

$(TEST_TARGET):
	${CC} -o ${TEST_TARGET} ${TEST_SRC} $(CXXFLAGS) -lcunit

clean:
	rm -f *.o $(TARGET) $(TEST_TARGET)

