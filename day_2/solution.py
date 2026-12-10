def steps_to_next(starting, ending):
    sequence = "roygbv"
    # cannot be -1, assume no bad input
    starting_index = sequence.find(starting)
    ending_index = sequence.find(ending)
    if ending_index > starting_index:
        return ending_index - starting_index
    else:
        return ending_index - starting_index + 6


def get_max_move(curr_position, available):
    max_step_count = 0
    max_step = ''
    for a in available:
        count =steps_to_next(curr_position, a)
        if count > max_step_count:
            max_step_count = count
            max_step = a
    return max_step

result = 0
result_2 = 0

with open("input.txt", "r") as f:
    # part 1
    content = f.read()
    curr = "r"
    for c in content:
        result += steps_to_next(curr, c)
        curr = c
    print(result)

    # part 2
    rearranged = ""
    inventory = content
    curr = "r"
    while len(inventory) > 0:
        available_steps = set(inventory)
        max_step = get_max_move(curr, available_steps)
        result_2 += steps_to_next(curr, max_step)
        rearranged += max_step
        curr = max_step
        inventory = inventory.replace(max_step, "", 1)
    print(rearranged, result_2)
