#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_N 15
#define MAX_GRID_SIZE 4

typedef struct Node {
	int grid[MAX_GRID_SIZE][MAX_GRID_SIZE];
	int g;
	int h;
	int f;
	int exp;
	int gst;
	int pst;
	int direction;
	struct Node* parent;
	struct Node* next;
} Node;

int gridSize;
Node* openList = NULL;
Node* closedList = NULL;

int scenarios[8][MAX_GRID_SIZE][MAX_GRID_SIZE] = {
	{ { 0, 0, 0 },{ 0, 0, 0 },{ 0, 0, 0 } },
	{ { 1, 2, 3 },{ 8, 0, 4 },{ 7, 6, 5 } },
	{ { 2, 8, 3 },{ 4, 0, 1 },{ 7, 6, 5 } },
	{ { 1, 2, 3 },{ 0, 4, 6 },{ 7, 5, 8 } },
	{ { 2, 8, 3 },{ 1, 6, 4 },{ 7, 0, 5 } },
	{ { 1, 3, 6 },{ 2, 5, 8 },{ 4, 7, 0 } },
	{ { 1, 3, 6, 10 },{ 2, 5, 9, 13 },{ 4, 8, 12, 15 },{ 7, 11, 14, 0 } },
	{ { 1, 3, 6, 10 },{ 2, 5, 9, 13 },{ 4, 8, 12, 15 },{ 7, 11, 14, 0 } }
};

int goalStates[8][MAX_GRID_SIZE][MAX_GRID_SIZE] = {
	{ { 0, 0, 0 },{ 0, 0, 0 },{ 0, 0, 0 } },
	{ { 1, 2, 3 },{ 4, 0, 8 },{ 7, 6, 5 } },
	{ { 1, 8, 3 },{ 4, 0, 2 },{ 7, 6, 5 } },
	{ { 1, 2, 3 },{ 4, 5, 6 },{ 7, 8, 0 } },
	{ { 1, 2, 3 },{ 8, 0, 4 },{ 7, 6, 5 } },
	{ { 0, 8, 6 },{ 7, 5, 3 },{ 4, 2, 1 } },
	{ { 1, 2, 4, 7 },{ 3, 5, 8, 13 },{ 6, 9, 12, 14 },{ 10, 11, 15, 0 } },
	{ { 0, 3, 5, 10 },{ 2, 4, 9, 13 },{ 6, 8, 12, 14 },{ 7, 11, 15, 1 } }
};

int checkMatch(int a[MAX_GRID_SIZE][MAX_GRID_SIZE], int b[MAX_GRID_SIZE][MAX_GRID_SIZE]) {
	for (int i = 0; i < gridSize; i++)
		for (int j = 0; j < gridSize; j++)
			if (a[i][j] != b[i][j]) return 0;
	return 1;
}

Node* createNode(int grid[MAX_GRID_SIZE][MAX_GRID_SIZE], int goal[MAX_GRID_SIZE][MAX_GRID_SIZE], Node* parent, int direction) {
	Node* node = (Node*)malloc(sizeof(Node));
	for (int i = 0; i < gridSize; i++)
		for (int j = 0; j < gridSize; j++)
			node->grid[i][j] = grid[i][j];

    if (parent == NULL)
        node->g = 0;
    else
        node->g = parent->g + 1;

	if (node->g > 10) return NULL;

	node->exp = 0;
	node->gst = checkMatch(node->grid, goal);
	node->pst = 0;
	node->parent = parent;
	node->next = NULL;

	return node;
}

void printState(Node* node) {
	switch (node->direction) {
	case 0: printf("\nMove UP:\n"); break;
	case 1: printf("\nMove DOWN:\n"); break;
	case 2: printf("\nMove LEFT:\n"); break;
	case 3: printf("\nMove RIGHT:\n"); break;
	case 4:
		node->exp = 1;
		node->pst = 1;
		break;
	}

	for (int i = 0; i < gridSize; i++) {
		for (int j = 0; j < gridSize; j++) {
			if (node->grid[i][j] == 0) printf("   -");
			else printf("%4d", node->grid[i][j]);
		}
		printf("\n");
	}
	printf("G=%d    H=%d    F=%d\n", node->g, node->h, node->f);
	printf("EXP=%d  GST=%d  PST=%d\n\n", node->exp, node->gst, node->pst);
}

int calculateH(int grid[][MAX_GRID_SIZE], int goal[][MAX_GRID_SIZE], int type) {
	int h = 0;
	if (type == 1) {
		for (int i = 0; i < gridSize; i++)
			for (int j = 0; j < gridSize; j++)
				if (grid[i][j] != goal[i][j] && grid[i][j] != 0)
					h++;
	}
	else {
		for (int i = 0; i < gridSize; i++)
			for (int j = 0; j < gridSize; j++) {
				int val = grid[i][j];
				if (val != 0) {
					for (int gi = 0; gi < gridSize; gi++)
						for (int gj = 0; gj < gridSize; gj++)
							if (goal[gi][gj] == val) {
								h += abs(i - gi) + abs(j - gj);
								gi = gridSize;
								break;
							}
				}
			}
	}
	return h;
}

void insertToOpenList(Node* node) {
	if (openList == NULL || node->f < openList->f) {
		node->next = openList;
		openList = node;
		return;
	}
	Node* current = openList;
	while (current->next != NULL && current->next->f <= node->f)
		current = current->next;

	node->next = current->next;
	current->next = node;
}

Node* popMinFNode() {
	if (openList == NULL) return NULL;
	Node* min = openList;
	openList = openList->next;
	min->next = NULL;
	return min;
}

int generateMoves(Node* current, int goal[][MAX_GRID_SIZE], int type) {
	printf("=============================================\n");
	printf("================= Level (%d) =================\n", current->g + 1);

	int i, j;
	for (int r = 0; r < gridSize; r++)
		for (int c = 0; c < gridSize; c++)
			if (current->grid[r][c] == 0) {
				i = r;
				j = c;

				r = gridSize;
				c = gridSize;
			}

	int di[] = { -1, 1, 0, 0 };
	int dj[] = { 0, 0, -1, 1 };

	for (int m = 0; m < 4; m++) {
		int ni = i + di[m];
		int nj = j + dj[m];
		if (ni >= 0 && ni < gridSize && nj >= 0 && nj < gridSize) {
			int newGrid[MAX_GRID_SIZE][MAX_GRID_SIZE];
			for (int r = 0; r < gridSize; r++)
				for (int c = 0; c < gridSize; c++)
					newGrid[r][c] = current->grid[r][c];

			newGrid[i][j] = newGrid[ni][nj];
			newGrid[ni][nj] = 0;

			Node* newNode = createNode(newGrid, goal, current, m);
			if (newNode == NULL) return -1;

			newNode->h = calculateH(newNode->grid, goal, type);
			newNode->f = newNode->g + newNode->h;
			newNode->direction = m;

			printState(newNode);

			Node* temp = closedList;
			int visited = 0;
			while (temp != NULL) {
				if (checkMatch(temp->grid, newGrid)) {
					visited = 1;
					printf("VISITED\n");
					break;
				}
				temp = temp->next;
			}
			if (!visited)
				insertToOpenList(newNode);
		}
	}
	return 0;
}

void printPath(Node* node) {
	if (node == NULL) return;
	node->direction = -1;
	printPath(node->parent);
	printState(node);
}

void freeMemory() {
	Node* temp;
	while (openList != NULL) {
		temp = openList;
		openList = openList->next;
		free(temp);
	}
	while (closedList != NULL) {
		temp = closedList;
		closedList = closedList->next;
		free(temp);
	}
}

int runNPuzzleSolver() {
	int choice, heuristicType, scenario;
	int initialState[MAX_GRID_SIZE][MAX_GRID_SIZE], goalState[MAX_GRID_SIZE][MAX_GRID_SIZE];
	int N;

	while (1) {
		printf("\n=== N-Puzzle Solver ===\n1. Solve Custom N-Puzzle\n2. Test Scenario from Appendix A/B\n3. Exit\nEnter your choice: ");
		scanf("%d", &choice);
		if (choice == 3) break;

		if (choice == 1 || choice == 2) {
			if (choice == 1) {
				printf("Enter N (8 or 15): ");
				scanf("%d", &N);
				if (N != 8 && N != 15) {
					printf("Invalid N!\n"); continue;
				}
				if (N == 8)
                    gridSize = 3;
                else
                    gridSize = 4;
			}
			else {
				printf("Select Scenario (1-7): ");
				scanf("%d", &scenario);
				if (scenario < 1 || scenario > 7) { printf("Invalid!\n"); continue; }
                    if (scenario <= 5) {
                        N = 8;
                        gridSize = 3;
                    }
                    else {
                        N = 15;
                        gridSize = 4;
                    }
			}

			printf("Select Heuristic Function:\n1. Tiles Out-of-Place\n2. Manhattan Distance\nEnter choice: ");
			scanf("%d", &heuristicType);
			if (heuristicType != 1 && heuristicType != 2) { printf("Invalid!\n"); continue; }

			if (choice == 1) {
				printf("Enter initial state:\n");
				for (int i = 0; i < gridSize; i++)
					for (int j = 0; j < gridSize; j++)
						scanf("%d", &initialState[i][j]);

				printf("Enter goal state:\n");
				for (int i = 0; i < gridSize; i++)
					for (int j = 0; j < gridSize; j++)
						scanf("%d", &goalState[i][j]);
			}
			else {
				for (int i = 0; i < MAX_GRID_SIZE; i++)
					for (int j = 0; j < MAX_GRID_SIZE; j++)
						initialState[i][j] = scenarios[scenario][i][j];
				for (int i = 0; i < gridSize; i++)
					for (int j = 0; j < gridSize; j++)
						goalState[i][j] = goalStates[scenario][i][j];
			}

			Node* initialNode = createNode(initialState, goalState, NULL, -1);
			initialNode->h = calculateH(initialNode->grid, goalState, heuristicType);
			initialNode->f = initialNode->g + initialNode->h;
			initialNode->direction = -1;
			insertToOpenList(initialNode);

			printf("\nInitial State:\n");
			for (int i = 0; i < gridSize; i++) {
				for (int j = 0; j < gridSize; j++)
                    if (initialState[i][j] == 0)
                        printf("%s%d ", "-" , initialState[i][j]);
                    else
                        printf("%s%d ", "", initialState[i][j]);

				printf("\n");
			}
			printf("Goal State:\n");
			for (int i = 0; i < gridSize; i++) {
				for (int j = 0; j < gridSize; j++)
                    if (goalState[i][j] == 0)
                    	printf("%s%d ",  "-", goalState[i][j]);
                    else
                        printf("%s%d ",  "", goalState[i][j]);

				printf("\n");
			}

			int selectedStates = 0;
			Node* goalNode = NULL;

			while (openList != NULL) {
				Node* current = popMinFNode();
				selectedStates++;
				if (current->gst == 1) {
					goalNode = current;
					current->pst = 1;
					for (Node* p = current; p != NULL; p = p->parent)
						p->pst = p->exp = 1;
					break;
				}
				current->next = closedList;
				closedList = current;
				current->direction = 4;
				printState(current);
				if (generateMoves(current, goalState, heuristicType) == -1)
					break;
			}

			if (goalNode != NULL) {
				printf("Goal Reached. Path:\n\n");
				printPath(goalNode);
				printf("Selected states: %d\nTotal moves: %d\nTree height: %d\n", selectedStates, goalNode->g, goalNode->g);
			}
			else {
				printf("Goal state not reachable!\n");
			}

			freeMemory();
		}
	}
	return 0;
}

int main() {
	return runNPuzzleSolver();
}
