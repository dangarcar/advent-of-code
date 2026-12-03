mat = []
while True:
    try:
        mat.append(input())
    except:
        break

n = len(mat)
m = len(mat[0])


ans = 0
for i in range(n):
    for j in range(m):
        if mat[i][j] != '#':
            continue

        for di in range(n):
            for dj in range(1,m):
                coords = [(i,j), (i+di,j+dj), (i+di+dj,j+dj-di), (i+dj,j-di)]

                if  all(0 <= c[0] < n and 0 <= c[1] < m for c in coords) \
                and len(coords) == len(set(coords)) \
                and all(mat[c[0]][c[1]] ==  '#' for c in coords):
                    #a = [''.join(['O' if (i,j) in coords else '.' for j in range(m)]) for i in range(n)]

                    #print()
                    print(coords)
                    #for e in a: print(e)
                    ans += 1

print(f"Part 2 answer: {ans}")