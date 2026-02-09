import matplotlib.pyplot as plt

h = []
time = []

with open("cutoff_time.txt", "r") as file:
    for line in file:
        if line.strip() != "":
            parts = line.split()
            h.append(int(parts[0]))
            time.append(float(parts[1]))
        else:
            continue

plt.figure()

plt.plot(h, time, marker = ".")
plt.xlabel("h (recursion stops at size 2^h)")
plt.ylabel("Run Time")
plt.title("Run Time vs h for Strassen Method with Naive Method after Size 2^h")

plt.grid(True)
plt.show()
            
    
