from collections import defaultdict, deque
from itertools import permutations


def bfs(start):
    q = deque()
    q.append(start)
    dist = {start: 0}

    while len(q) > 0:
        u = q.popleft()
        
        for v in adj[u]:
            if not v in dist:
                dist[v] = dist[u] + 1
                q.append(v)

    return dist

def dist(a, b):
    return (b[0] - a[0], b[1] - a[1])

def getCoords(cc, oo, ox, oy):
    px = (bfss[oo][cc] + bfss[ox][cc]) // 2
    py = (bfss[oo][cc] + bfss[oy][cc]) // 2

    return (px, py)

def check(oo, ox, oy):
    assert(bfss[oo][ox] == bfss[oo][oy])

    p1 = getCoords('1', oo, ox, oy)
    p2 = getCoords('2', oo, ox, oy)
    p3 = getCoords('3', oo, ox, oy)
    
    dists = [
        dist(dist(p1, p2), dist(ap1, ap2)), 
        dist(dist(p1, p3), dist(ap1, ap3))
    ]

    return (sum(e[0] for e in dists), sum(e[1] for e in dists))



adj = defaultdict(list)
while True:
    try:
        (a, b) = input().split('-')
        for v in b.split(','):
            adj[a].append(v)
            adj[v].append(a)
    except:
        break

corners = [v for v in adj if len(adj[v]) == 2]
bfss = {v:bfs(v) for v in corners}
ap1,ap2,ap3 = (47,30), (29,59), (56,35)

for oo,ox,oy in permutations(corners, 3):
    if bfss[oo][ox] != bfss[oo][oy]:
        continue

    if check(oo, ox, oy) == (0,0):
        p1 = getCoords('1', oo, ox, oy)
        pC = getCoords('2026', oo, ox, oy)
        
        dx = ap1[0]-p1[0]
        dy = ap1[1]-p1[1]
        
        print(f"Part 2 answer: {pC[0]+dx},{pC[1]+dy}")