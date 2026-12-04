POS = [c for c in "roygbv"]

but = ""    
pat = ""   
while True:
    try:
        pat += input()
    except:
        break

print(pat)

for n in range(1, len(pat)+1):
    buf = ["." for _ in range(n)]
    for j in range(n):
        for i in range(0, len(pat)//n):
            if i*n+j < len(pat) and pat[i*n+j] != '?':
                if buf[j] != '.' and pat[i*n+j] != buf[j]:
                    buf[j] = 'X'
                else:
                    buf[j] = pat[i*n+j]

    if all(c != 'X' for c in buf):
        break


print(f"Part 2 answer: {len(buf)}")
