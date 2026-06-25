#!/usr/bin/env python3
"""
Family Tree Manager
- Stores members and relationships in CSV files
- Renders a visual tree PNG via Graphviz
- Supports: parent-child, spouse, divorced, sibling, adopted, step-parent
"""

import csv
import os
import subprocess
import sys
from graphviz import Digraph

MEMBERS_FILE = "family_members.csv"
RELATIONS_FILE = "family_relations.csv"

RELATION_STYLES = {
    "parent":      {"label": "parent of",   "color": "#2c7bb6", "style": "solid",  "dir": "forward", "arrowhead": "normal"},
    "spouse":      {"label": "married to",  "color": "#d7191c", "style": "solid",  "dir": "none",    "arrowhead": "none"},
    "divorced":    {"label": "divorced",    "color": "#fdae61", "style": "dashed", "dir": "none",    "arrowhead": "none"},
    "sibling":     {"label": "sibling",     "color": "#1a9641", "style": "dotted", "dir": "none",    "arrowhead": "none"},
    "half-sibling":{"label": "sibling",     "color": "#1a4341", "style": "dotted", "dir": "none",    "arrowhead": "none"},
    "adopted":     {"label": "adopted",     "color": "#9e5fbe", "style": "dashed", "dir": "forward", "arrowhead": "open"},
    "step-parent": {"label": "step-parent", "color": "#e66101", "style": "dashed", "dir": "forward", "arrowhead": "empty"},
}

NODE_COLORS = {
    "male":    "#aec6e8",
    "female":  "#f4c2c2",
    "unknown": "#d3d3d3",
}


# ── CSV helpers ────────────────────────────────────────────────────────────────

def load_members():
    members = {}
    if os.path.exists(MEMBERS_FILE):
        with open(MEMBERS_FILE, newline="", encoding="utf-8") as f:
            for row in csv.DictReader(f):
                members[row["id"]] = row
    return members


def save_members(members):
    fieldnames = ["id", "name", "birth_year", "death_year", "gender", "notes"]
    with open(MEMBERS_FILE, "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=fieldnames)
        w.writeheader()
        for m in members.values():
            w.writerow({k: m.get(k, "") for k in fieldnames})


def load_relations():
    relations = []
    if os.path.exists(RELATIONS_FILE):
        with open(RELATIONS_FILE, newline="", encoding="utf-8") as f:
            for row in csv.DictReader(f):
                relations.append(row)
    return relations


def save_relations(relations):
    fieldnames = ["from_id", "to_id", "relation"]
    with open(RELATIONS_FILE, "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=fieldnames)
        w.writeheader()
        w.writerows(relations)


# ── ID generation ──────────────────────────────────────────────────────────────

def next_id(members):
    if not members:
        return "P001"
    nums = [int(k[1:]) for k in members if k.startswith("P") and k[1:].isdigit()]
    return f"P{(max(nums) + 1):03d}" if nums else "P001"


# ── Core actions ───────────────────────────────────────────────────────────────

def add_member(members):
    print("\n── Add Family Member ──")
    name = input("Full name: ").strip()
    if not name:
        print("Name cannot be empty.")
        return
    birth = input("Birth year (leave blank if unknown): ").strip()
    death = input("Death year (leave blank if living): ").strip()
    gender = ""
    while gender not in ("m", "f", "u", ""):
        gender = input("Gender [m/f/u (unknown)]: ").strip().lower()
    gender_map = {"m": "male", "f": "female", "u": "unknown", "": "unknown"}
    notes = input("Notes (optional): ").strip()

    mid = next_id(members)
    members[mid] = {
        "id": mid,
        "name": name,
        "birth_year": birth,
        "death_year": death,
        "gender": gender_map[gender],
        "notes": notes,
    }
    save_members(members)
    print(f"✓ Added {name} with ID {mid}")


def list_members(members):
    if not members:
        print("\n  (no members yet)")
        return
    print(f"\n{'ID':<6} {'Name':<25} {'Born':<6} {'Died':<6} {'Gender'}")
    print("─" * 55)
    for m in sorted(members.values(), key=lambda x: x["name"]):
        died = m.get("death_year") or "—"
        born = m.get("birth_year") or "—"
        print(f"{m['id']:<6} {m['name']:<25} {born:<6} {died:<6} {m.get('gender','unknown')}")


def add_relation(members, relations):
    if len(members) < 2:
        print("\nNeed at least 2 members to add a relationship.")
        return
    list_members(members)
    print("\n── Add Relationship ──")
    from_id = input("From person ID: ").strip().upper()
    to_id   = input("To person ID: ").strip().upper()
    if from_id not in members:
        print(f"ID {from_id} not found.")
        return
    if to_id not in members:
        print(f"ID {to_id} not found.")
        return
    if from_id == to_id:
        print("Cannot relate a person to themselves.")
        return

    print("Relation types:", ", ".join(RELATION_STYLES.keys()))
    rel = input("Relation type: ").strip().lower()
    if rel not in RELATION_STYLES:
        print(f"Unknown relation '{rel}'.")
        return

    # Avoid exact duplicate
    for r in relations:
        if r["from_id"] == from_id and r["to_id"] == to_id and r["relation"] == rel:
            print("That relationship already exists.")
            return

    relations.append({"from_id": from_id, "to_id": to_id, "relation": rel})
    save_relations(relations)
    print(f"✓ {members[from_id]['name']} → {rel} → {members[to_id]['name']}")


def remove_member(members, relations):
    list_members(members)
    mid = input("\nEnter ID to remove: ").strip().upper()
    if mid not in members:
        print("ID not found.")
        return
    name = members[mid]["name"]
    confirm = input(f"Remove {name} and all their relationships? [y/N]: ").strip().lower()
    if confirm != "y":
        print("Cancelled.")
        return
    del members[mid]
    before = len(relations)
    relations[:] = [r for r in relations if r["from_id"] != mid and r["to_id"] != mid]
    save_members(members)
    save_relations(relations)
    print(f"✓ Removed {name} ({before - len(relations)} relationships deleted)")


def edit_member(members):
    list_members(members)
    mid = input("\nEnter ID to edit: ").strip().upper()
    if mid not in members:
        print("ID not found.")
        return
    m = members[mid]
    print(f"Editing {m['name']} (press Enter to keep current value)")
    for field in ("name", "birth_year", "death_year", "gender", "notes"):
        cur = m.get(field, "")
        val = input(f"  {field} [{cur}]: ").strip()
        if val:
            m[field] = val
    save_members(members)
    print(f"✓ Updated {m['name']}")


def list_relations(members, relations):
    if not relations:
        print("\n  (no relationships yet)")
        return
    print(f"\n{'From':<20} {'Relation':<12} {'To'}")
    print("─" * 55)
    for r in relations:
        fn = members.get(r["from_id"], {}).get("name", r["from_id"])
        tn = members.get(r["to_id"], {}).get("name", r["to_id"])
        print(f"{fn:<20} {r['relation']:<12} {tn}")


def remove_relation(members, relations):
    list_relations(members, relations)
    if not relations:
        return
    print("\nEnter the two IDs and relation to remove:")
    from_id = input("From ID: ").strip().upper()
    to_id   = input("To ID: ").strip().upper()
    rel     = input("Relation: ").strip().lower()
    before  = len(relations)
    relations[:] = [
        r for r in relations
        if not (r["from_id"] == from_id and r["to_id"] == to_id and r["relation"] == rel)
    ]
    if len(relations) < before:
        save_relations(relations)
        print("✓ Relationship removed.")
    else:
        print("No matching relationship found.")


# ── Rendering ──────────────────────────────────────────────────────────────────

def render_tree(members, relations, output_name="family_tree"):
    if not members:
        print("No members to render.")
        return

    dot = Digraph("FamilyTree", format="png")
    dot.attr(rankdir="TB", bgcolor="white", fontname="Helvetica")
    dot.attr("graph", pad="0.5", nodesep="0.6", ranksep="0.8")
    dot.attr("node", fontname="Helvetica", fontsize="11")
    dot.attr("edge", fontname="Helvetica", fontsize="9")

    # Nodes
    for m in members.values():
        gender = m.get("gender", "unknown")
        fill   = NODE_COLORS.get(gender, NODE_COLORS["unknown"])
        years  = ""
        if m.get("birth_year") or m.get("death_year"):
            b = m.get("birth_year") or "?"
            d = m.get("death_year") or ""
            years = f"\n{b}" + (f" – {d}" if d else "")
        label = f"{m['name']}{years}"
        shape = "ellipse" if gender == "female" else "box"
        dot.node(
            m["id"], label=label,
            shape=shape, style="filled,rounded",
            fillcolor=fill, color="#555555",
            penwidth="1.2",
        )

    # Edges
    seen_undirected = set()
    for r in relations:
        fid, tid, rel = r["from_id"], r["to_id"], r["relation"]
        if fid not in members or tid not in members:
            continue
        style_cfg = RELATION_STYLES.get(rel, RELATION_STYLES["parent"])

        # For undirected edges (spouse, divorced, sibling) avoid drawing twice
        key = tuple(sorted([fid, tid])) + (rel,)
        if style_cfg["dir"] == "none":
            if key in seen_undirected:
                continue
            seen_undirected.add(key)

        dot.edge(
            fid, tid,
            label=style_cfg["label"],
            color=style_cfg["color"],
            style=style_cfg["style"],
            dir=style_cfg["dir"],
            arrowhead=style_cfg["arrowhead"],
            fontcolor=style_cfg["color"],
        )

    # Legend
    with dot.subgraph(name="cluster_legend") as leg:
        leg.attr(label="Legend", style="rounded", color="#cccccc", fontsize="10")
        prev = None
        for rel, cfg in RELATION_STYLES.items():
            node_id = f"_leg_{rel}"
            leg.node(node_id, label=rel, shape="plaintext", fontsize="9")
            if prev:
                leg.edge(
                    prev, node_id,
                    color=cfg["color"], style=cfg["style"],
                    dir=cfg["dir"], arrowhead=cfg["arrowhead"],
                    constraint="false",
                )
            prev = node_id

    out_path = dot.render(output_name, cleanup=True)
    print(f"✓ Tree saved to: {out_path}")

    # Display inline in kitty terminal
    try:
        subprocess.run(["kitten", "icat", out_path], check=True)
    except FileNotFoundError:
        print("(kitten not found — run: kitten icat family_tree.png)")

    return out_path


# ── Main menu ──────────────────────────────────────────────────────────────────

def main():
    members   = load_members()
    relations = load_relations()

    print("=" * 45)
    print("       Family Tree Manager")
    print(f"  {len(members)} members · {len(relations)} relationships")
    print("=" * 45)

    menu = {
        "1": ("Add member",          lambda: add_member(members)),
        "2": ("List members",        lambda: list_members(members)),
        "3": ("Edit member",         lambda: edit_member(members)),
        "4": ("Remove member",       lambda: remove_member(members, relations)),
        "5": ("Add relationship",    lambda: add_relation(members, relations)),
        "6": ("List relationships",  lambda: list_relations(members, relations)),
        "7": ("Remove relationship", lambda: remove_relation(members, relations)),
        "8": ("Render tree (PNG)",   lambda: render_tree(members, relations)),
        "9": ("Quit",                None),
    }

    while True:
        print()
        for k, (label, _) in menu.items():
            print(f"  {k}. {label}")
        choice = input("\nChoice: ").strip()
        if choice == "9":
            print("Goodbye!")
            break
        if choice in menu:
            _, action = menu[choice]
            if action:
                action()
        else:
            print("Invalid choice.")


if __name__ == "__main__":
    main()