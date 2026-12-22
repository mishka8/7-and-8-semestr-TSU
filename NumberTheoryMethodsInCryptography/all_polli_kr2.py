def factorize(number):
    factors = {}
    divisor = 2
    while divisor * divisor <= number:
        while number % divisor == 0:
            factors[divisor] = factors.get(divisor, 0) + 1
            number //= divisor
        divisor = 3 if divisor == 2 else divisor + 2

    if number > 1:
        factors[number] = factors.get(number, 0) + 1
    return factors


def multiplicative_order(g, n):
    order = n - 1
    for prime in factorize(order):
        while order % prime == 0:
            candidate = order // prime
            value = pow(g, candidate, n)
            print(f"{g}^({order}/{prime}) mod {n} = {g}^{candidate} mod {n} = {value}")
            if value != 1:
                break
            order = candidate
    return order


def table_residue(n, g, h, order, modulus):
    exponent = order // modulus
    base = pow(g, exponent, n)
    target = pow(h, exponent, n)
    print(f"\nТаблица по модулю {modulus}")
    print(f"k = {order} / {modulus} = {exponent}")
    print(f"a = g^k mod {n} = {g}^{exponent} mod {n} = {base}")
    print(f"b = h^k mod {n} = {h}^{exponent} mod {n} = {target}")
    print("  j   | a^j mod n")

    residue = None
    value = 1
    for j in range(modulus):
        print(f"{j:5} | {base}^{j} mod {n} = {value}")
        if value == target:
            residue = j
        value = value * base % n

    if residue is None:
        raise ValueError("Дискретный логарифм не существует.")
    print(f"При j = {residue} значение в таблице равно b = {target}.")
    print(f"Значит, x ≡ {residue} (mod {modulus}).")
    return residue


def discrete_log(n, g, h):
    if n < 2 or factorize(n) != {n: 1}:
        raise ValueError("n должно быть простым числом.")

    g %= n
    h %= n
    if g == 0 or h == 0:
        raise ValueError("g и h должны быть ненулевыми по модулю n.")

    factors = factorize(n - 1)
    product = " * ".join(
        str(prime) if power == 1 else f"{prime}^{power}"
        for prime, power in factors.items()
    )
    print(f"\nn - 1 = {n} - 1 = {n - 1} = {product or '1'}")
    order = multiplicative_order(g, n)
    print(f"Порядок g по модулю {n} равен {order}.")
    if pow(h, order, n) != 1:
        raise ValueError("Дискретный логарифм не существует.")

    congruences = []
    for prime, power in factorize(order).items():
        modulus = prime ** power
        congruences.append((table_residue(n, g, h, order, modulus), modulus))

    if not congruences:
        return 0, order

    print("\nКитайская теорема об остатках")
    product = " * ".join(str(modulus) for _, modulus in congruences)
    print(f"M = {product} = {order}")
    terms = []
    for i, (residue, modulus) in enumerate(congruences, start=1):
        quotient = order // modulus
        inverse = pow(quotient, -1, modulus)
        term = residue * quotient * inverse
        print(f"\nx ≡ {residue} (mod {modulus})")
        print(f"M_{i} = {order} / {modulus} = {quotient}")
        print(f"z_{i} = {inverse}, так как {quotient} * {inverse} mod {modulus} = 1")
        print(f"{residue} * {quotient} * {inverse} = {term}")
        terms.append(term)

    total = sum(terms)
    result = total % order
    addition = " + ".join(str(term) for term in terms)
    print(f"\nx ≡ ({addition}) mod {order} = {total} mod {order} = {result}")
    return result, order


def main():
    try:
        n = int(input("Введите n: "))
        g = int(input("Введите g: "))
        h = int(input("Введите h: "))
    except ValueError:
        print("Введите три целых числа.")
        return

    try:
        x, period = discrete_log(n, g, h)
    except ValueError as error:
        print(error)
        return

    print(f"\nОтвет: x = {x}")
    print(f"Все решения: x ≡ {x} (mod {period})")
    print(f"Проверка: {g}^{x} mod {n} = {pow(g, x, n)}")


if __name__ == "__main__":
    main()
