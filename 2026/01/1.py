def main():
    nums = []
    while True:
        try:
            nums.append(int(input()))        
        except:
            break

    m = dict()
    for e in nums:
        if not e in m:
            m[e] = 0

        m[e] += 1

    a = sorted(m, key=m.get)

    print(f"Part 1 answer: {a[-1]*a[-2]*a[-3]}")
    print(f"Part 2 answer: {a[0]*a[1]*a[2]}")
    

if __name__ == "__main__":
    main()