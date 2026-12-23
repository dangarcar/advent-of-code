from collections import defaultdict

KIND_BETWEEN = "between"
KIND_PROJ = "proj"
KIND_SUM = "sum"

adj = defaultdict(list)
sols = dict()

def parse(str):
    v = str.split(" ")

    if v[2] == 'at':
        a, b = v[3].split(',')
        sols[v[0]] = (int(a), int(b)) # store it already

    elif v[2] == 'between':
        adj[v[0]].append((KIND_BETWEEN, v[3], v[5]))
        adj[v[3]].append((KIND_PROJ, v[0], v[5]))
        adj[v[5]].append((KIND_PROJ, v[0], v[3]))

    else:
        a, b = v[2].split(',')
        adj[v[0]].append((KIND_SUM, int(a), int(b), v[4]))
        adj[v[4]].append((KIND_SUM, -int(a), -int(b), v[0]))

visited = set()
def solve(k):
    if k in sols:
        return sols[k]  

    visited.add(k)

    for v in adj[k]:
        kind = v[0]

        if kind == KIND_PROJ and not v[1]in visited and not v[2] in visited:
            a = solve(v[1])
            b = solve(v[2])

            sols[k] = (2*a[0] - b[0], 2*a[1] - b[1])

        elif kind == KIND_BETWEEN and not v[1] in visited and not v[2] in visited:
            a = solve(v[1])
            b = solve(v[2])

            sols[k] = ((a[0]+b[0]) // 2, (a[1]+b[1]) // 2)

        elif kind == KIND_SUM and not v[3] in visited:
            a = solve(v[3])

            sols[k] = (a[0] + v[1], a[1] + v[2])
        
        else: 
            print(kind, "NOOOOOOOOO")

    return sols[k]

"""def transverse(k):
    visited.add(k)

    for v in adj[k]:
        kind = v[0]
    
        if (kind == KIND_PROJ or kind == KIND_BETWEEN) and not v[1] in visited and not v[2] in visited:
                transverse(v[1])
                transverse(v[2])
    
        elif kind == KIND_SUM and not v[3] in visited:
            transverse(v[3])"""

while True:
    try:
        parse(input())
    except:
        break

print(solve("X"))
print(len(adj), len(visited))