"""Welche C-Dateien zum Original-Abenteuer gehoeren. Stufe 2 baut ohne sie (ABENTEUER_LADEN) und laedt abenteuer/schicksalsklinge/."""
ABENTEUER = {f"seg{i:03d}" for i in (*range(68, 74), *range(77, 92), *range(109, 119))} | {"schicksalsklinge", "sk_sonderfaelle", "sk_wege"}
SCHALTER = "-DABENTEUER_LADEN"


def ohne_abenteuer(dateien):
    return [p for p in dateien if p.stem not in ABENTEUER]
