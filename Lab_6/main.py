import time
import subList

def sub_python(list1, list2):
    start_time = time.time() 
    result = []
    for i in range(len(list1)):
        result.append(list1[i] - list2[i])
    end_time = time.time()   
    return end_time - start_time

sizes = [10000, 50000, 100000]

for n in sizes:
    a = list(range(n))
    b = list(range(n))

    t_cpp = subList.sub(a, b)
    t_py = sub_python(a, b)

    print(f"Размер: {n} | C++: {t_cpp:.4f} с | Python: {t_py:.4f} с")