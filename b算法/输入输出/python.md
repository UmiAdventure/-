## 
```
import sys

for line in sys.stdin:

    a = line.split()

    print(int(a[0]) + int(a[1]))
```

## a+b
```
import sys
for line in sys.stdin:
    if line.strip():
        a, b = map(int, line.split())
        print(a + b)
```