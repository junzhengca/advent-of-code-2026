import { readFile } from 'node:fs/promises';

async function readInput() {
    const data = await readFile('./input.txt', 'utf-8')
    const lines = data.split('\n')
    const count = new Map()
    for (const line of lines) {
        if (!count.has(line)) {
            count.set(line, 1)
        } else {
            count.set(line, count.get(line) + 1)
        }
    }
    // this has to be the most unoptimized garbage i have ever written
    const all_counts = Array.from(count.values()).sort().reverse()
    const top_3 = all_counts.slice(0, 3) // skeptical because can be duplicate counts
    const bottom_3 = all_counts.slice(all_counts.length - 3, all_counts.length)
    console.log(top_3)
    console.log(bottom_3)
    let result = 1 // identity
    let bottom_result = 1
    for (const [key, val] of count.entries()) {
        if (top_3.indexOf(val) >= 0) {
            console.log(key, val)
            result *= key
        }
        if (bottom_3.indexOf(val) >= 0) {
            console.log(key, val)
            bottom_result *= key
        }
    }
    console.log(result, bottom_result)
}

readInput()