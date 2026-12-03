from collections import Counter

KYS = ['r', 'o', 'y', 'g', 'b', 'v']
path = input()
cont = Counter(path)
curr = 0
possible = set(cont.keys())
pos = 0

while len(possible) > 0:
    possible.remove(KYS[curr])
    pos += 6*(cont[KYS[curr]]-1 + int(curr == 0))
    
    for i in reversed(range(6)):
        if KYS[(curr + i) % 6] in possible:
            curr = (curr + i) % 6
            pos += i
            break

print(f"Part 2 answer: {pos}")