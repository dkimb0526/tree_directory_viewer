tree: tree_directory_viewer.c
	gcc tree_directory_viewer.c -o tree

run: tree
	./tree

clean:
	rm -f tree

.PHONY: run clean