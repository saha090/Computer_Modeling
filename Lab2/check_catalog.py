"""Independent check of HYG cube membership at selected epochs."""
import csv
from pathlib import Path


def main():
    epochs = (0, 31090, 100000)
    groups = {year: set() for year in epochs}
    path = Path(__file__).parent / "data" / "Stars.csv"
    with path.open(encoding="utf-8-sig", newline="") as stream:
        for count, row in enumerate(csv.DictReader(stream), 1):
            pos = [float(row[k]) for k in "xyz"]
            vel = [float(row["v" + k] or 0) for k in "xyz"]
            for year in epochs:
                if all(abs(x + year * v) <= 500 / 3.261563777
                       for x, v in zip(pos, vel)):
                    groups[year].add(row["id"])
    print("Records:", count)
    for year, ids in groups.items():
        print(year, "inside:", len(ids), "entered:", len(ids - groups[0]),
              "left:", len(groups[0] - ids))
    if count != 119614 or [len(groups[t]) for t in epochs] != [52805, 52790, 52779]:
        raise SystemExit("Unexpected result for the bundled catalogue")


if __name__ == "__main__":
    main()
