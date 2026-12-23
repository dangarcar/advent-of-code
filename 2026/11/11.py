acc = 2026

while True:
    try:   
        v = input().split('if')
        if len(v) == 2 and not eval(v[1]):
            continue

        acc = eval(v[0].split('=')[1])
    except:
        break

print(acc)