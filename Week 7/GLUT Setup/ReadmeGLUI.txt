GLUI configuration
1) Extract the LinkerFilesForGLUI.zip
2) file libglui.a -> copy and put under Dev-Cpp\MinGW32\lib
3) file glui.h -> copy and put under Dev-Cpp\MinGW32\include\GL
4) in your project->option->parameters-> Linkers
	add the following line of text
	-lglui -lglut32 -lglu32 -lopengl32 -lgdi32 -lwinmm -lstdc++s