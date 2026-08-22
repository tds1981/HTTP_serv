# Имя исполняемого файла, который получим в результате сборки
TARGET = Myserv

# Используем компилятор g++ с дополнительными опциями
CXX = g++
CXXFLAGS = -Wall -std=c++20 
FLAGS = -lpq -lpqxx -lssl -lcrypto

# Задаём списки исходных файлов
SRCS = main.cpp HTTP.cpp HTTPS.cpp

# Список объектов OBJS создаём из списка SRCS, заменяя .cpp на .o
OBJS = $(SRCS:.cpp=.o)

# Правило по умолчанию для сборки всего проекта говорит, что для сборки 'program' требуется, чтобы были собраны цели из списка OBJS, и только тогда можно приступить к сборке 'program'
$(TARGET):
	$(CXX) $(SRCS) $(FLAGS) -o $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)


