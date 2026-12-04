i = 0
s = 0
L1:
_t0 = i < 4
ifFalso _t0 goto L2
_t1 = s + i
s = _t1
_t2 = i + 1
i = _t2
goto L1
L2:
print s