"""
Generador de casos de prueba para el problema AniMarathon.
Genera archivos en code/implementation/data/inputs/ con formato testcases_{n}_{i}.txt
"""

import os
import random
import string

# Directorio de salida relativo al script
SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
OUTPUT_DIR = os.path.join(SCRIPT_DIR, "..", "data", "inputs")

# Pool de nombres de anime para generar nombres únicos
ANIME_PREFIXES = [
    "shonen", "mecha", "romcom", "slice", "isekai", "mahou", "shoujo",
    "seinen", "josei", "kodomo", "harem", "ecchi", "horror", "mystery",
    "scifi", "fantasy", "sports", "music", "school", "military",
    "cyber", "steam", "neo", "dark", "light", "super", "ultra", "mega",
    "hyper", "cosmic", "astro", "lunar", "solar", "crimson", "azure",
    "golden", "silver", "shadow", "phantom", "dragon", "demon", "angel",
]

ANIME_SUFFIXES = [
    "quest", "days", "nova", "cafe", "saga", "wars", "blade", "gate",
    "rise", "fall", "dawn", "dusk", "chronicles", "legends", "tales",
    "academy", "fighters", "rangers", "heroes", "world", "realm",
    "knights", "force", "strike", "burst", "spark", "storm", "dream",
    "heart", "soul", "spirit", "wind", "flame", "frost", "thunder",
    "zero", "alpha", "omega", "prime", "nexus", "core", "edge",
]


def generate_anime_names(n):
    """Genera n nombres de anime únicos sin espacios."""
    names = set()
    while len(names) < n:
        prefix = random.choice(ANIME_PREFIXES)
        suffix = random.choice(ANIME_SUFFIXES)
        name = f"{prefix}_{suffix}"
        # Si ya existe, agregar un número
        if name in names:
            name = f"{name}{random.randint(1, 999)}"
        names.add(name)
    return list(names)


def generate_testcase(n, min_chapters, max_chapters, M, E,
                      min_duration, max_duration,
                      min_cost, max_cost,
                      min_satisfaction, max_satisfaction,
                      min_bonus, max_bonus):
    """
    Genera un caso de prueba con los parámetros dados.
    Retorna un string con el contenido del archivo.
    """
    lines = []
    lines.append(f"{n} {M} {E}")

    anime_names = generate_anime_names(n)

    for name in anime_names:
        q = random.randint(min_chapters, max_chapters)
        b = random.randint(min_bonus, max_bonus)
        lines.append(f"{name} {q} {b}")

        for _ in range(q):
            t = random.randint(min_duration, max_duration)
            c = random.randint(min_cost, max_cost)
            v = random.randint(min_satisfaction, max_satisfaction)
            lines.append(f"{t} {c} {v}")

    return "\n".join(lines) + "\n"


def generate_small_cases():
    """Casos pequeños: n in {3, 5, 8}, para validar fuerza bruta vs DP."""
    cases = []
    for n in [1, 2, 3, 4, 5, 6, 7, 8]:
        for i in range(1, 6):  # 5 casos por cada n
            content = generate_testcase(
                n=n,
                min_chapters=1, max_chapters=3,
                M=random.randint(100, 300),
                E=random.randint(50, 150),
                min_duration=20, max_duration=60,
                min_cost=5, max_cost=30,
                min_satisfaction=10, max_satisfaction=70,
                min_bonus=5, max_bonus=30,
            )
            cases.append((n, i, content))
    return cases


def generate_medium_cases():
    """Casos medianos: n in {20, 40, 80}, para comparar greedy vs DP."""
    cases = []
    for n in [10, 20, 30, 40, 50, 60, 70, 80, 90]:
        for i in range(1, 6):  # 5 casos por cada n
            content = generate_testcase(
                n=n,
                min_chapters=1, max_chapters=6,
                M=random.randint(500, 2000),
                E=random.randint(200, 800),
                min_duration=15, max_duration=70,
                min_cost=5, max_cost=40,
                min_satisfaction=10, max_satisfaction=100,
                min_bonus=10, max_bonus=60,
            )
            cases.append((n, i, content))
    return cases


def generate_large_cases():
    """Casos grandes: n in {100, 150, 200}, para medir rendimiento."""
    cases = []
    for n in [100, 120, 140, 160, 180, 200, 250]:
        for i in range(1, 6):  # 5 casos por cada n
            content = generate_testcase(
                n=n,
                min_chapters=1, max_chapters=10,
                M=random.randint(2000, 10000),
                E=random.randint(1000, 5000),
                min_duration=10, max_duration=90,
                min_cost=5, max_cost=50,
                min_satisfaction=5, max_satisfaction=150,
                min_bonus=15, max_bonus=100,
            )
            cases.append((n, i, content))
    return cases


def main():
    random.seed(42)  # Seed fija para reproducibilidad

    os.makedirs(OUTPUT_DIR, exist_ok=True)

    all_cases = []
    all_cases.extend(generate_small_cases())
    all_cases.extend(generate_medium_cases())
    all_cases.extend(generate_large_cases())

    for n, i, content in all_cases:
        filename = f"testcases_{n}_{i}.txt"
        filepath = os.path.join(OUTPUT_DIR, filename)
        with open(filepath, "w") as f:
            f.write(content)
        print(f"Generado: {filename}")

    print(f"\nTotal: {len(all_cases)} casos de prueba generados en {os.path.abspath(OUTPUT_DIR)}")


if __name__ == "__main__":
    main()
