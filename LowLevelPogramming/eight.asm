; Построить таблицу значений функции
; y = (sqrt(x) + 1) / (2 + arctg(x))^2
; при x от 0,50 до 1,00 с шагом 0,05.
; Ввод: начало, конец и шаг - 0.5 1 0.05.

section .text
    global _start

_start:
    fninit; режим округления x87: к ближайшему
    xor edi, edi; индекс вводимого параметра
read_parameter:
    lea esi, [prompt_offsets]
    lea ecx, [prompt_start]
    add ecx, [esi + edi*4]
    lea esi, [prompt_lengths]
    mov edx, [esi + edi*4]
    mov eax, 4
    mov ebx, 1
    int 0x80

    xor esi, esi; накопленные цифры
    mov ebp, -1 ; -1 до разделителя, затем число дробных цифр
    xor r12d, r12d; была ли хотя бы одна цифра

read_byte:
    mov eax, 3
    xor ebx, ebx
    lea ecx, [input_byte]
    mov edx, 1
    int 0x80
    test eax, eax
    js number_error
    jz finish_parameter

    movzx eax, byte [input_byte]
    cmp al, 10
    je finish_parameter
    cmp al, 13
    je read_byte
    cmp al, ','
    je decimal_mark
    cmp al, '.'
    je decimal_mark
    sub eax, '0'
    cmp eax, 9
    ja number_error
    mov r12d, 1
    test ebp, ebp
    js save_digit
    inc ebp
    cmp ebp, 2
    ja number_error
;добавляет цифру к числу
save_digit:
    imul esi, esi, 10
    add esi, eax
    cmp esi, max_cents
    ja number_error
    jmp read_byte

;считаем цифры в дробной части
decimal_mark:
    cmp ebp, -1
    jne number_error
    xor ebp, ebp
    jmp read_byte


finish_parameter:
    test r12d, r12d
    jz number_error
    cmp ebp, 2
    je store_parameter
    imul esi, esi, 10
    cmp ebp, 1
    je store_parameter
    imul esi, esi, 10

;сохраняем и проверяем параметры 
store_parameter:
    cmp esi, max_cents
    ja number_error
    lea rax, [inputs]
    mov [rax + rdi*4], esi
    inc edi
    cmp edi, 3
    jb read_parameter

    mov eax, [x_start]
    cmp eax, [x_end]
    ja range_error
    cmp dword [x_step], 0
    je range_error
    mov [x_cents], eax

    mov eax, 4
    mov ebx, 1
    lea ecx, [header]
    mov edx, header_len
    int 0x80

;регистры сопроцесора x87 образуют стек
;st(0) - вершина стека
;st(1) - следующий

next_x:
    fild dword [x_cents];кладем в стек число
    fidiv dword [hundred]
    fstp qword [x];сохраняем в стеке 

    ; Знаменатель: (2 + arctg(x))^2.
    fld qword [x]                   ; st0 = x - берем x из памяти 
    fld1                            ; st0 = 1, st1 = x - кладем единицу наверх
    fpatan                          ; st0 = arctg(x / 1) - вычисляет арктангенс для st0 st1 
    fiadd dword [two]               ; st0 = 2 + arctg(x) - прибавляем два 
    fmul st0, st0                   ; st0 = знаменатель - умножаем вершину на саму себя

    ; Числитель: sqrt(x) + 1.
    fld qword [x]                   ;загружаем x st0 = x, st1 = знаменатель
    fsqrt                           ;st0 = sqrt(x) st1 = знаменатель - берем корень из вершины
    fld1                            ;st0 = 1, st1 = sqrt(x) st2 = знаменатель - кладем на вершину единицу 
    faddp st1, st0                  ; st0 = числитель, st1 = знаменатель - сумируем и получаем числитель
    fdivrp st1, st0                 ; st0 = числитель / знаменатель - делим и получаем результат функции

    fimul dword [million]           
    fistp dword [y_scaled]          ; округлить y * 1000000, освободить стек x87

    ; Записать до трёх целых цифр x и две дробные.
    mov eax, [x_cents]
    xor edx, edx
    div dword [hundred]             ; eax = целая часть, edx = сотые
    mov esi, edx                    ; сохранить сотые
    mov word [x_integer], '  '      ; очистить две ведущие позиции
    lea rdi, [x_integer + 2]
    mov ebx, 10
;запись x и y в таблицу 
x_digit:
    xor edx, edx
    div ebx
    add dl, '0'
    mov [rdi], dl
    dec rdi
    test eax, eax
    jnz x_digit

    mov eax, esi
    xor edx, edx
    div ebx; eax = десятые, edx = сотые
    add al, '0'
    add dl, '0'
    mov [x_fraction], al
    mov [x_fraction + 1], dl

    ; Выделить целую часть y и шесть цифр после запятой.
    mov eax, [y_scaled]
    xor edx, edx
    div dword [million]; eax = целая часть, edx = дробные цифры
    add al, '0'
    mov [y_integer], al
    mov eax, edx
    lea rdi, [y_fraction + 5]; начать с последней цифры
    mov ecx, 6
y_digit:
    xor edx, edx
    div ebx
    add dl, '0'
    mov [rdi], dl
    dec edi
    dec ecx
    jnz y_digit

    mov eax, 4
    mov ebx, 1
    lea ecx, [row]
    mov edx, row_len
    int 0x80

    mov eax, [x_step]
    add [x_cents], eax
    mov eax, [x_end]
    cmp [x_cents], eax
    jle next_x

    mov eax, 1
    xor ebx, ebx
    int 0x80

number_error:
    lea ecx, [bad_number]
    mov edx, bad_number_len
    jmp print_error
range_error:
    lea ecx, [bad_range]
    mov edx, bad_range_len
print_error:
    mov eax, 4
    mov ebx, 2
    int 0x80
    mov eax, 1
    mov ebx, 1
    int 0x80


default rel

max_cents equ 99999

section .data
    header db "     x          y", 10
    header_len equ $ - header

    prompt_start db "Начало диапазона: "
    prompt_end db "Конец диапазона: "
    prompt_step db "Шаг: "
    prompts_end:
    prompt_offsets dd prompt_start - prompt_start, prompt_end - prompt_start, prompt_step - prompt_start
    prompt_lengths dd prompt_end - prompt_start, prompt_step - prompt_end, prompts_end - prompt_step
    bad_number db "error", 10
    bad_number_len equ $ - bad_number
    bad_range db "error", 10
    bad_range_len equ $ - bad_range

    row db ' '
    x_integer db '  0', ','
    x_fraction db '00', '      '
    y_integer db '0', ','
    y_fraction db '000000', 10
    row_len equ $ - row

    align 4
    hundred dd 100
    million dd 1000000
    two dd 2

section .bss
    inputs:
    x_start resd 1                  ; начало, конец и шаг в сотых
    x_end resd 1
    x_step resd 1
    input_byte resb 1
    x_cents resd 1
    x resq 1
    y_scaled resd 1
