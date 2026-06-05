section .data
    val3 dq 3.0
    val6 dq 6.0
    val05 dq 0.5

section .text
global f1, df1, f2, df2, f3, df3

; f1(x) = 3 / ((x-1)^2 + 1)
f1:
    push ebp
    mov ebp, esp
    fld qword [ebp + 8]  ; x
    fld1
    fsubp                ; x-1
    fld st0
    fmulp                ; (x-1)^2
    fld1
    faddp                ; (x-1)^2+1
    fld qword [val3]     ; 3
    fxch
    fdivp                ; 3 / ((x-1)^2+1)
    pop ebp
    ret

; df1(x) = -6*(x-1) / ((x-1)^2+1)^2
df1:
    push ebp
    mov ebp, esp
    fld qword [ebp + 8]  ; x
    fld1
    fsubp                ; x-1
    fld st0
    fld st0
    fmulp                ; (x-1)^2, x-1
    fld1
    faddp                ; (x-1)^2+1, x-1
    fld st0
    fmulp                ; ((x-1)^2+1)^2, x-1
    fld qword [val6]     ; 6
    fchs                 ; -6, ((x-1)^2+1)^2, x-1
    fxch st2
    fmulp st2, st0       ; -6*(x-1), ((x-1)^2+1)^2
    fxch
    fdivrp               ; -6*(x-1) / ((x-1)^2+1)^2
    pop ebp
    ret

; f2(x) = sqrt(x) + 0.5
f2:
    push ebp
    mov ebp, esp
    fld qword [ebp + 8]  ; x
    fsqrt                ; sqrt(x)
    fld qword [val05]    ; 0.5
    faddp                ; sqrt(x)+0.5
    pop ebp
    ret

; df2(x) = 1 / (2*sqrt(x))
df2:
    push ebp
    mov ebp, esp
    fld qword [ebp + 8]  ; x
    fsqrt                ; sqrt(x)
    fadd st0             ; 2*sqrt(x)
    fld1
    fdivrp               ; 1 / (2*sqrt(x))
    pop ebp
    ret

; f3(x) = e^{-x}
f3:
    push ebp
    mov ebp, esp
    fld qword [ebp + 8]  ; x
    fchs                 ; -x
    fldl2e               ; log2(e)
    fmulp                ; -x*log2(e)
    fld st0
    frndint
    fsub st1, st0        ; frac, int
    fxch
    f2xm1                ; 2^frac - 1
    fld1
    faddp                ; 2^frac
    fscale               ; 2^(frac+int) = e^{-x}
    fstp st1
    pop ebp
    ret

; df3(x) = -e^{-x}
df3:
    push ebp
    mov ebp, esp
    fld qword [ebp + 8]  ; x
    fchs                 ; -x
    fldl2e               ; log2(e)
    fmulp                ; -x * log2(e)
    fld st0
    frndint              ; integer part
    fsub st1, st0        ; frac, int
    fxch
    f2xm1                ; 2^frac - 1
    fld1
    faddp                ; 2^frac
    fscale               ; 2^(frac+int) = e^{-x}
    fstp st1
    fchs                 ; -e^{-x}
    pop ebp
    ret
