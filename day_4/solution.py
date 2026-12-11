def is_valid_repeating_prefix(prefix, barcode):
    printed_barcode = prefix
    while len(printed_barcode) < len(barcode):
        printed_barcode += prefix
    if printed_barcode[0:len(barcode)] == barcode:
        return True
    else:
        return False

def shortest_prefix_length(barcode):
    for i in range(1, len(barcode) + 1):
        if is_valid_repeating_prefix(barcode[0:i], barcode):
            return len(barcode[0:i])
    print(barcode, 'none')

def all_perm(barcode):
    possible_colors = "roygbv"
    perms = []
    if "?" in barcode:
        for c in possible_colors:
            perms += all_perm(barcode.replace("?", c, 1))
    else:
        return [barcode]
    return perms


def min_cost(barcode):
    all_possible_barcodes = all_perm(barcode)
    shortest = 0
    for b in all_possible_barcodes:
       shortest_for_b = shortest_prefix_length(b)
       if shortest == 0 or shortest_for_b < shortest:
           shortest = shortest_for_b
    return shortest

with open('./input.txt', 'r') as f:
    content = f.read().split('\n')
    total_cost = 0
    for i in range(len(content)):
        line = content[i]
        print(i)
        if line != '':
            total_cost += min_cost(line)

    print("total_cost", total_cost)
    