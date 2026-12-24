#!/usr/bin/env python3
"""Independent stdlib verifier for Erdős #238 census. No shared code with C census."""
import json, sys
R=json.load(open("results.json"))
def sieve(n):
    b=bytearray(b"\x01")*(n+1); b[0:2]=b"\x00\x00"
    for i in range(2,int(n**0.5)+1):
        if b[i]: b[i*i:n+1:i]=b"\x00"*(((n-i*i)//i)+1)
    return [i for i in range(n+1) if b[i]]
def isprime(n):
    if n<2: return False
    for p in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if n%p==0: return n==p
    d=n-1; s=0
    while d%2==0: d//=2; s+=1
    for a in [2,325,9375,28178,450775,9780504,1795265022]:  # deterministic <2^64
        if a%n==0: continue
        x=pow(a,d,n)
        if x in (1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def check_block(D,first,last,length):
    primes=[n for n in range(first,last+1) if isprime(n)]
    return (len(primes)==length and primes[0]==first and primes[-1]==last
            and all(primes[i+1]-primes[i]>D for i in range(len(primes)-1)))
# 1) independent recomputation to 2e6, compare checkpoints <=1e6
primes=sieve(2000000)
Ds=[2,4,6,10,20,50,100]
for ck in R["checkpoints"]:
    X=ck["X"]
    if X>1000000: continue
    ps=[p for p in primes if p<=X]
    assert len(ps)==ck["pi"], (X,len(ps),ck["pi"])
    for D in Ds:
        best=run=1; bad=0
        for i in range(1,len(ps)):
            if ps[i]-ps[i-1]<=D: bad+=1; run=1
            else: run+=1; best=max(best,run)
        e=ck["D"][str(D)]
        assert best==e["R"] and bad==e["B"], (X,D,best,bad,e)
    print("recomputed checkpoint",X,"OK")
# 2) verify final record blocks directly (consecutive primes, gaps>D)
fin=R["checkpoints"][-1]
for D in Ds:
    e=fin["D"][str(D)]
    assert check_block(D,e["first"],e["last"],e["R"]), (D,e)
    print("final block D",D,"R",e["R"],"verified")
# 3) pi checkpoints against known values
known={1000:168,10000:1229,100000:9592,1000000:78498,10000000:664579,
       100000000:5761455,1000000000:50847534,10000000000:455052511}
for ck in R["checkpoints"]:
    assert ck["pi"]==known[ck["X"]], ck
print("pi checkpoints OK")
# 4) negative controls: mutated claims must be rejected
e=fin["D"]["2"]
assert not check_block(2,e["first"],e["last"],e["R"]+1)
assert not check_block(2,e["first"]+2,e["last"],e["R"])
assert not check_block(1000000,e["first"],e["last"],e["R"])
print("negative controls OK")
print("VERIFY PASS")
