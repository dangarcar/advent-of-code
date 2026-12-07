def parseKey(keyStr):
    pat = keyStr[1:-1]
    
    ans: tuple[str,int,int] = ('',0,0)
    arrows = pat.split('->')
    if pat == 'oct':
        ans = ('oct',None,None)
    elif pat == 'bksp':
        ans = ('bksp',None,None)
    elif pat[0] == '*':
        ans = ('mul', int(pat[1:]), None)
    elif pat[0] == '/':
        ans = ('div', int(pat[1:]))
    elif len(arrows) == 2:
        ans = ('swt', int(arrows[0]), int(arrows[1]))
    else:
        ans = ('psh', int(pat), None)

    return ans


def applyKey(key, n):
    if key[0] == 'oct':
        n = int(f"{n:o}")
    elif key[0] == 'bksp':
        n = n // 10
    elif key[0] == 'mul':
        n = n * key[1]
    elif key[0] == 'div':
        n = n // key[1]
    elif key[0] == 'swt':
        n = int(str(n).replace(str(key[1]), str(key[2])))
    elif key[0] == 'psh':
        n = n*10 + key[1]

    return n



keys = [parseKey(s) for s in input().split(" ")]
visited = {0}
stack = [0]

while len(stack):
    u = stack.pop()

    for k in keys:
        v = applyKey(k, u)
        if v < 10000 and not v in visited:
            visited.add(v)
            stack.append(v)

print(sum(e for e in visited))
