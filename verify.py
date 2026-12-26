# Independent brute force to 10^6 via prime set; witness/planted controls
X=10**6
comp=bytearray(X+1); primes=set()
for i in range(2,X+1):
    if not comp[i]:
        primes.add(i)
        if i*i<=X:
            step=i; start=i*i
            comp[start:X+1:step]=b'\x01'*(((X-start)//step)+1)
def exc(n):
    k=0
    while (1<<k)<n:
        if n-(1<<k) in primes: return False
        k+=1
    return True
cnt=sum(1 for n in range(1,X+1,2) if exc(n))
print("exceptions<=10^6 brute:",cnt)
assert cnt==39541
first=[n for n in range(1,3000,2) if exc(n)][:60]
assert first[:5]==[1,127,149,251,331] and first[-1]==2669
assert exc(127) and not exc(129) and not exc(3)  # 129=127+2, 3=2+1
# Erdős progression members in range are exceptions
for m in range(3):
    n=7629217+m*11184810
    # primality of n-2^k by trial division
    def is_p(x):
        if x<2: return False
        d=2
        while d*d<=x:
            if x%d==0: return False
            d+=1 if d==2 else 2
        return True
    assert all(not is_p(n-(1<<k)) for k in range(24) if (1<<k)<n)
print("verify16 PASS brute_1e6=39541 controls ok progression ok")
