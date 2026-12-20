build: string array stack queue list set map error date json math regexp

tests: string array stack queue list set map error date json math regexp
	./testing/string.elf
	./testing/array.elf
	./testing/stack.elf
	./testing/queue.elf
	./testing/list.elf
	./testing/set.elf
	./testing/map.elf
	./testing/error.elf
	./testing/date.elf
	./testing/json.elf
	./testing/math.elf
	./testing/regexp.elf

clean:
	rm -rvf ./testing/*.elf

string: stimela/string.hpp testing/string.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/string.elf testing/string.cpp

array: stimela/array.hpp testing/array.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/array.elf testing/array.cpp

stack: stimela/stack.hpp testing/stack.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/stack.elf testing/stack.cpp

queue: stimela/queue.hpp testing/queue.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/queue.elf testing/queue.cpp

list: stimela/list.hpp testing/list.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/list.elf testing/list.cpp

set: stimela/set.hpp testing/set.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/set.elf testing/set.cpp

map: stimela/map.hpp testing/map.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/map.elf testing/map.cpp

error: stimela/error.hpp testing/error.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/error.elf testing/error.cpp

date: stimela/date.hpp testing/date.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/date.elf testing/date.cpp

json: stimela/json.hpp testing/json.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/json.elf testing/json.cpp

math: stimela/math.hpp testing/math.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/math.elf testing/math.cpp

regexp: stimela/regexp.hpp testing/regexp.cpp
	g++ -std=c++11 -g -O0 -Wall -Wextra -Wpedantic -I. -o testing/regexp.elf testing/regexp.cpp