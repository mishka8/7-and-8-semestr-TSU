; Лабораторная работа 9, вариант 4
; ln(1 + x) = x - x^2/2 + x^3/3 - x^4/4 + ...
;сходится при -1 < x <= 1
;x0 - точка в которой вычесляется функция
;eps - порог остановки суммирования

section .text
    global _start

_start:
    FINIT ; инициализация
    
    
    mov     eax, 4 
    mov     ebx, 1 
    mov     ecx, descriptionMsg
    mov     edx, lenDescriptionMsg
    int     80h

    ;воод x0 eps
    ;читаем число и записываем его в вершину стека 
    mov     eax, 4 
    mov     ebx, 1 
    mov     ecx, inputXMsg
    mov     edx, lenInputXMsg
    int     80h

    call    ReadFloat
    FSTP    qword [x0] ;сохраняем число в x0 и снимаем из стека 

    mov     eax, 4 
    mov     ebx, 1 
    mov     ecx, inputEpsMsg
    mov     edx, lenInputEpsMsg
    int     80h

    call    ReadFloat
    FSTP    qword [eps] ;тоже самое для eps

    ;тут проверяет
    ; если x0 > 1, то ошибка
    FLD     qword [x0]  ; st0: x0 - загружаем x0
    FLD1                ; st0: 1, st1: x0 - загружаем 1
    FCOMIP  st0, st1    ; сравниваем 1 с x0, и ставим флаги и выталкиваем st0 
    FSTP    st0         ; выталкиваем x0
    jb      Error       ; 1 < x0 

    ; если x0 <= -1, то ошибка
    FLD1                        ; st0: 1 - загружаем 1 
    FCHS                        ; st0: -1 меняем знак
    FLD     qword [x0]          ; st0: x0, st1: -1 загружаем x0
    FCOMIP  st0, st1            ; сравниваем x0 с -1, выталкиваем st0
    FSTP    st0                 ; выталкиваем -1
    jbe     Error               ; x0 < -1 или x0 = -1, то ошибка

    ; если eps <= 0, то ошибка
    FLD     qword [eps]         ; st0: eps - загружаем eps
    FTST                        ; сравниваем st0 с 0 и оставляем eps в стеке
    FSTSW   ax                  ; копируем состояние в ax
    SAHF                        ; переносим биты из ah и ставим флаги
    FSTP    st0                 ; выталкиваем eps
    jbe     Error               ; eps <= 0, то ошибка

    ;для первого члена a = x0 n = 1 t = a/n
    FLDZ                        ; st0: result = 0 - кладем 0 на вершину это будет наша сумма 
    FLD     qword [x0]          ; st0: x0, st1: result = 0 - берем x0 из памяти
    mov     esi, 1              ; esi: 1 = n. Это номер члена 

    MainLoop:

        mov     [Integer], esi  ; кладем значение esi в пямять esi = n
        FLD     st0             ; st0: a, st1: a, st2: result - кладем копию a наверх
        FIDIV   dword [Integer] ; st0: a / n (текущий член) - делим вершину то есть a на n по формуле 
        FLD     st0             ; st0: a / n, st1: a / n, st2: a, st3: result - 
                                ;копируем a/n для того чтобы сохранить его в стеке
        FABS                    ; st0: a / n - берем модуль вершины 
        FLD     qword [eps]     ; st0: eps, st1: a / n, st2: a / n - загружаем eps на вершину
        FCOMIP  st0, st1        ; сравниваем eps с a / n, выталкиваем eps

        FSTP    st0             ; выталкиваем a / n по модулю , в стеке: a / n, a, result 
        FADDP   st2, st0        ; st2: st2 + st0 и вытакливаем a / n; стек: a, result - прибавляем к сумме
        jae     MainEnd         ; если eps >= a/n - то точность достигнута

        FMUL    qword [x0] ; a = a * x0 - подготавливаем следубщий член умножаем числитель на x0
        FCHS               ; a = -a * x0 - меняем знак т.к в ряду меняются знаки 
        inc     esi        ; прибавляем n 
        jmp     MainLoop

    MainEnd:
        FSTP    st0 ; убираем a, в стеке только result
        FSTP    qword [result] ;записываем результат в result

    ; Стандартная функция
    ; ln(1+x) = ln2 * log2(1+x)
    FLDLN2                        ; st0: ln(2) - загружаем константу 
    FLD1                          ; st0: 1, st1: ln2 - кладем единицу
    FADD    qword [x0]            ; st0: 1 + x0 - прибавляем x0
    FYL2X                         ; st0: st1 * log2(st0). Получили ln(1 + x0) по сути переводим двоичный логарифм в натуральный 
    FSTP    qword [functionValue] ; кладем результат кладем в functionValue

    mov     eax, 4
    mov     ebx, 1
    mov     ecx, outMsg
    mov     edx, lenOutMsg
    int     80h

    FLD     qword [result] ; st0: сумма ряда загружаем и выводим 
    call    PrintFloat

    mov     eax, 4
    mov     ebx, 1
    mov     ecx, NewLine
    mov     edx, 1
    int     80h

    mov     eax, 4
    mov     ebx, 1
    mov     ecx, outFuncMsg
    mov     edx, lenOutFuncMsg
    int     80h

    FLD     qword [functionValue] ;загружаем что получилось в функции и выводим 
    call    PrintFloat

    mov     eax, 4
    mov     ebx, 1
    mov     ecx, NewLine
    mov     edx, 1
    int     80h

    mov     eax, 4
    mov     ebx, 1
    mov     ecx, outDiffMsg
    mov     edx, lenOutDiffMsg
    int     80h

    FLD     qword [result]          ; кладем сумму ряда 
    FSUB    qword [functionValue]   ; кладем значение функции
    FABS                            ; берем модуль и печатаем 
    call    PrintFloat

    mov     eax, 4
    mov     ebx, 1
    mov     ecx, NewLine
    mov     edx, 1
    int     80h

    ;выводим количество итераций 
    mov     eax, 4
    mov     ebx, 1
    mov     ecx, outIterationsMsg
    mov     edx, lenOutIterationsMsg
    int     80h

    ; Переводим число итераций из esi в десятичные цифры.
    mov     eax, esi
    mov     ebx, 10
    mov     edi, BUFFER + 19
    mov     byte [edi], 0xA

    IterationDigits:
        xor     edx, edx
        div     ebx
        add     dl, '0'
        dec     edi
        mov     [edi], dl
        test    eax, eax
        jnz     IterationDigits

    mov     eax, 4
    mov     ebx, 1
    mov     ecx, edi
    mov     edx, BUFFER + 20
    sub     edx, edi
    int     80h

    jmp     Exit

    Error:
        mov     eax, 4
        mov     ebx, 1
        mov     ecx, errorMsg
        mov     edx, lenErrorMsg
        int     80h
        jmp     Exit

    Exit:
        mov     eax, 1          ; sys_exit
        xor     ebx, ebx        ; код возврата 0
        int     80h

    ; PrintFloat выводит число из st0
    ; Вывод 6 знаков после точки. Число от 0 до 4294.967295
    PrintFloat:
        mov     byte [flagSign], 0
        FTST
        FSTSW   ax
        SAHF
        jae     NotNegative
        FCHS
        mov     byte [flagSign], 1

        NotNegative:
        FIMUL   dword [CONST_MILLION]
        FISTP   qword [IntegerValue]

        mov     eax, [IntegerValue]
        mov     edx, [IntegerValue + 4]
        mov     ecx, [CONST_MILLION]

        div     ecx

        mov     ebp, eax
        mov     edi, BUFFER + 19

        mov     ecx, 6
        ContinueLoop:
            mov     eax, edx
            xor     edx, edx
            mov     ebx, 10
            ; eax - частное
            ; edx - цифра
            div     ebx
            add     dl, '0'
            mov     [edi], dl
            dec     edi
            mov     edx, eax
            dec     ecx
            jnz     ContinueLoop

        mov     byte [edi], '.'
        dec     edi

        mov     eax, ebp
        IntegerLoop:
            xor     edx, edx
            mov     ebx, 10
            div     ebx
            add     dl, '0'
            mov     [edi], dl
            dec     edi
            test    eax, eax
            jnz     IntegerLoop

        cmp     byte [flagSign], 0
        je      NoMinus
        mov     byte [edi], '-'
        dec     edi
        NoMinus:
        inc     edi
        mov     eax, 4
        mov     ebx, 1
        mov     ecx, edi
        mov     edx, BUFFER + 20
        sub     edx, edi
        int     80h

        ret

    ReadFloat:
        FLDZ
        xor     ebp, ebp
        xor     edi, edi
        mov     byte [flagDot], 0
        mov     byte [flagMinus], 0

        ReadLoop:
            mov     eax, 3
            xor     ebx, ebx
            mov     ecx, symbol
            mov     edx, 1
            int     80h

            cmp     eax, 0
            jle     LoopEnd

            cmp     byte [symbol], 0xA
            je      LoopEnd

            cmp     byte [symbol], '-'
            je      Minus

            cmp     byte [symbol], '.'
            je      Dot
            cmp     byte [symbol], ','
            je      Dot

            cmp     byte [symbol], '0'
            jb      Error
            cmp     byte [symbol], '9'
            ja      Error

            movzx   eax, byte [symbol]
            sub     eax, '0'
            mov     [digit], eax
            FIMUL   dword [TEN]
            FIADD   dword [digit]
            inc     ebp

            cmp     byte [flagDot], 0
            je      ReadLoop
            inc     edi
            jmp     ReadLoop

        Minus:
            cmp     byte [flagMinus], 0
            jne     Error
            cmp     ebp, 0
            jne     Error
            cmp     byte [flagDot], 0
            jne     Error
            mov     byte [flagMinus], 1
            jmp     ReadLoop

        Dot:
            cmp     byte [flagDot], 0
            jne     Error
            mov     byte [flagDot], 1
            jmp     ReadLoop

        LoopEnd:
            cmp     ebp, 0
            jz      Error

            Loop2:
                cmp     edi, 0
                jz      LoopEnd2
                FIDIV   dword [TEN]
                dec     edi
                jmp     Loop2
            LoopEnd2:

            cmp     byte [flagMinus], 0
            je      Positive
            FCHS
            Positive:

        ret

section .data
    descriptionMsg    db "функция: ln(1 + x)", 0xA
                      db "ряд тейлора: x - x^2/2 + x^3/3 - x^4/4 + ...", 0xA
    lenDescriptionMsg equ $ - descriptionMsg

    inputXMsg      db  "x_0: "
    lenInputXMsg   equ $ - inputXMsg
    inputEpsMsg    db  "eps: "
    lenInputEpsMsg equ $ - inputEpsMsg

    errorMsg       db  "Error!", 0xA
    lenErrorMsg    equ $ - errorMsg

    outMsg         db  "результат - : "
    lenOutMsg      equ $ - outMsg
    outFuncMsg     db  "Ln(1 + x): "
    lenOutFuncMsg  equ $ - outFuncMsg
    outDiffMsg     db  "разница: "
    lenOutDiffMsg  equ $ - outDiffMsg

    outIterationsMsg    db  "Количество итераций: "
    lenOutIterationsMsg equ $ - outIterationsMsg

    NewLine        db  0xA

    CONST_MILLION  dd  1000000
    TEN            dd  10

section .bss
    x0             resq 1
    eps            resq 1
    result         resq 1
    functionValue  resq 1
    Integer        resd 1
    IntegerValue   resq 1
    digit          resd 1
    flagDot        resb 1
    flagSign       resb 1
    flagMinus      resb 1
    symbol         resb 1
    BUFFER         resb 20
    
