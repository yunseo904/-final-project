CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

OBJS = main.o Entry.o File.o Directory.o

skku_sh: $(OBJS)
	$(CXX) $(CXXFLAGS) -o skku_sh $(OBJS)

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) skku_sh