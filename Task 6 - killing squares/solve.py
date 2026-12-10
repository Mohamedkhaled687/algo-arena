memo: dict[int,list[tuple[int,int]]] = {}

def solve(n: int) -> list[tuple[int,int]]:
    if n == 0:   
        return []
    if n in memo:
        return memo[n]
    
    tooth_pick_list = list(solve(n - 2))

    tooth_pick_list.append((0, n - 1))

    for i in range (int((n-2)/2)):
        tooth_pick_list.append((2*i + 2 , n - 1))

    for i in range (int((n-2)/2)):
        tooth_pick_list.append((n - 1, 2*i + 2))

    memo[n] = tooth_pick_list
    return memo[n]

def print_board(n: int, removed: list[tuple[int, int]]):
    grid_size = n + 1
    grid = [[' ' for _ in range(grid_size)] for _ in range(grid_size)]

    for r in range(grid_size):
        for c in range(grid_size):
            if r % 2 == 0 and c % 2 == 0:
                grid[r][c] = '+'
            elif r % 2 == 0 and c % 2 == 1:
                grid[r][c] = '-'
            elif r % 2 == 1 and c % 2 == 0:
                grid[r][c] = '|'

    for r, c in removed:
        grid[r][c] = ' '

    print(f"\nBoard Visualization ({n}x{n}):")
    for row in grid:
        print(" ".join(row))


if __name__ == "__main__":

    n = 8

    removed_toothpicks = solve(n)

    print(f"Minimum toothpicks removed for {n}x{n} board: {len(removed_toothpicks)}")
    print("Coordinates (row, col):")
    print(removed_toothpicks)

    print_board(n, removed_toothpicks)