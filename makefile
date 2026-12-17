build: string array stack queue list set map error

tests: string array stack queue list set map error
	./testing/string.elf
	./testing/array.elf
	./testing/stack.elf
	./testing/queue.elf
	./testing/list.elf
	./testing/set.elf
	./testing/map.elf
	./testing/error.elf

clean:
	rm -rvf testing/*.elf

string: stimela/string.hpp
	g++ -g -std=c++11 -Wall -Werror -pedantic -I. -o testing/string.elf testing/string.cpp

array: stimela/array.hpp
	g++ -g -std=c++11 -Wall -Werror -pedantic -I. -o testing/array.elf testing/array.cpp

stack: stimela/stack.hpp
	g++ -g -std=c++11 -Wall -Werror -pedantic -I. -o testing/stack.elf testing/stack.cpp

queue: stimela/queue.hpp
	g++ -g -std=c++11 -Wall -Werror -pedantic -I. -o testing/queue.elf testing/queue.cpp

list: stimela/list.hpp
	g++ -g -std=c++11 -Wall -Werror -pedantic -I. -o testing/list.elf testing/list.cpp

set: stimela/set.hpp
	g++ -g -std=c++11 -Wall -Werror -pedantic -I. -o testing/set.elf testing/set.cpp

map: stimela/map.hpp
	g++ -g -std=c++11 -Wall -Werror -pedantic -I. -o testing/map.elf testing/map.cpp

error: stimela/error.hpp
	g++ -g -std=c++11 -Wall -Werror -pedantic -I. -o testing/error.elf testing/error.cpp