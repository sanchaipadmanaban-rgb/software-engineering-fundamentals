import csv
from pathlib import Path

THRESHOLD = 1000.0

def load_transactions(path: Path):
    with path.open(newline="", encoding="utf-8") as file:
        return [
            {
                "id": row["id"],
                "amount": float(row["amount"]),
                "country": row["country"],
            }
            for row in csv.DictReader(file)
        ]

def high_value_transactions(transactions, threshold=THRESHOLD):
    return [t for t in transactions if t["amount"] >= threshold]

def main():
    path = Path(__file__).parent.parent / "data" / "transactions.csv"
    transactions = load_transactions(path)

    total = sum(t["amount"] for t in transactions)
    flagged = high_value_transactions(transactions)

    print(f"Transactions: {len(transactions)}")
    print(f"Total value: {total:.2f}")
    print(f"High-value transactions: {len(flagged)}")

    for transaction in flagged:
        print(
            f"FLAG {transaction['id']}: "
            f"{transaction['amount']:.2f} {transaction['country']}"
        )

if __name__ == "__main__":
    main()
