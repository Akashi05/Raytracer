##
## EPITECH PROJECT, 2024
## B-OOP-400-COT-4-1-raytracer-romaric.dega
## File description:
## Makefile
##

BINARY = raytracer

PRIMITIVES = src/primitives/cone/cone.cpp \
			src/primitives/cylindre/cylindre.cpp \
			src/primitives/plane/plane.cpp \
			src/primitives/sphere/sphere.cpp\
			src/primitives/triangle/triangle.cpp \
			src/composite/composite.cpp \

SCENE = src/scene/Scene.cpp \
		src/parsing/parsing.cpp \
		src/scene/SceneFactory.cpp

TRANSLATION = src/translation/Translation.cpp \
			src/translation/Rotation.cpp

LIGHT = src/lights/AmbientLight.cpp \
		src/lights/DirectionalLight.cpp

OTHERS 	= 	*~	\
		*.log	\
		a.out	\
		*.o	\
		$(BINARY)	\
		rm -f ./lib/*.so\
		rm -f unit_tests\
		rm -f *.gcda\
		rm -f *.gcno

all:
	g++ -g3 $(PRIMITIVES) $(SCENE) $(TRANSLATION) $(LIGHT) src/main.cpp -o $(BINARY) -lm -lconfig++ -L/usr/lib -I/usr/include -lsfml-graphics -lsfml-window -lsfml-system

clean:
		rm -Rf $(OTHERS)

fclean: clean

re : fclean all

raytracer:	fclean all

unit_tests: fclean
			g++ -o unit_tests tests/test.cpp -Iinclude -lcriterion --coverage

tests_run: unit_tests
			./unit_tests
