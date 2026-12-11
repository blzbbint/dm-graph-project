dm_graph: graph.c dfs.c bfs.c dijkstra.c graph.h
	gcc -Wall -finput-charset=UTF-8 -fexec-charset=UTF-8 -o dm_graph graph.c dfs.c bfs.c dijkstra.c

clean:
	rm -f dm_graph *.o
