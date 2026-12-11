'''
My solution for part 1 is so bad I had to rewrite it, but it was correct :)
'''

from pathlib import Path


def shortest_pattern_period(barcode):
    for period in range(1, len(barcode) + 1):
        residue_colors = [None] * period
        valid = True

        for i, color in enumerate(barcode):
            if color == '?':
                continue

            residue = i % period
            if residue_colors[residue] is None:
                residue_colors[residue] = color
            elif residue_colors[residue] != color:
                valid = False
                break

        if valid:
            return period

    return len(barcode)


with (Path(__file__).parent / 'input.txt').open() as f:
    barcode = ''.join(f.read().split())

print("total_cost", shortest_pattern_period(barcode))

