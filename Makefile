graph: graph.c dfs.c bfs.c dijkstra.c graph.h
	gcc -Wall -o graph graph.c dfs.c bfs.c dijkstra.c

clean:
	rm -f graph *.o
