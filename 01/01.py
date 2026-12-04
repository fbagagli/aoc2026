#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.12"
# dependencies = [
#     "typer",
# ]
# ///

from pathlib import Path
import typer


def search_key_given_value(d, v):
    for k,_v in d.items():
        if _v == v:
            return k


def main(name: Path):
    with name.open() as f:
        # data acquisition
        lines = f.readlines()
        values = [int(el) for el in lines]
        # frequency evaluation
        freq = {}
        for el in values:
            if el in freq.keys():
                freq[el] += 1
            else:
                freq[el] = 0
        # print(freq)
        # frequency array
        freq_array = []
        for k,v in freq.items():
            freq_array.append(v)
        # print(freq_array)
        # sort freq array
        freq_array_sorted = sorted(freq_array, reverse=True)
        M = {}
        M[0] = (search_key_given_value(freq, freq_array_sorted[0]))
        del freq[M[0]]
        M[1] = (search_key_given_value(freq, freq_array_sorted[1]))
        del freq[M[1]]
        M[2] = (search_key_given_value(freq, freq_array_sorted[2]))
        print(f"most frequents: {M[0]*M[1]*M[2]}")
        ############
        freq_array_sorted = sorted(freq_array)
        m = {}
        m[0] = (search_key_given_value(freq, freq_array_sorted[0]))
        del freq[m[0]]
        m[1] = (search_key_given_value(freq, freq_array_sorted[1]))
        del freq[m[1]]
        m[2] = (search_key_given_value(freq, freq_array_sorted[2]))
        print(f"less frequents: {m[0]*m[1]*m[2]}")


if __name__ == "__main__":
    typer.run(main)
