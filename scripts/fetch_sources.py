"""Fetch the exact library and decompiler revisions used by the matching build."""
import subprocess
from modules import ROOT

REPOS = {
    "decomp-permuter": ("simonlindholm/decomp-permuter", "860b6d95b5350c2677c89b0c195c7bf3bb6bad0b"),
    "awds": ("sturmds/advance-wars-dual-strike-decomp", "47864817dc01b491422fe6e9f02c8be6752efa7e"),
    "pokediamond": ("pret/pokediamond", "b623abef1b4dfe204ca50aab42447ac00c134290"),
    "GameSpy": ("nitrocaster/GameSpy", "d1deb2d1a951cf77933dda040b8d311cc09815a7"),
    "m2c": ("matt-kempster/m2c", "c632946b8cfbe8fce442b522dba92dfa72f1f317"),
    "NitroSDK": ("ntrtwl/NitroSDK", "1302d791946b31809527a343b2c5d84f1c85111d"),
    "NitroSystem": ("ntrtwl/NitroSystem", "d636fb5d2b212e8736f09859fff447be2bd0ac85"),
    "NitroDWC": ("ntrtwl/NitroDWC", "9136bfa0bf3a5123ce560e6cd47017456e4c130b"),
    "NitroWiFi": ("ntrtwl/NitroWiFi", "9b762d812906b941d9e2d35cf16be7a44586a884"),
    "pokebw2": ("fuddlesworth/pokebw2", "0d9be105b563c48dbff260a1e8d2e127f91ae35b"),
    "aletheia": ("Project-Holon/aletheia", "47a6f2793f623d0ee27a646a9f88ac803ace7aec"),
    "khdays": ("Yokimitsuro/khdays-decomp", "93535afd7ca082f3d856bbf1cadae65be16d44ba"),
    "sonicrush": ("RushRE/SonicRushAdventure-Decomp", "fb9b7e4dd9b5babbc114d6165f0279352bd11ecc"),
}

def fetch():
    for name,(repo,commit) in REPOS.items():
        directory=ROOT/"tools"/name
        if not (directory/".git").exists():
            directory.mkdir(parents=True,exist_ok=True)
            subprocess.run(["git","init","-q",directory],check=True)
            subprocess.run(["git","-C",directory,"remote","add","origin",f"https://github.com/{repo}.git"],check=True)
            subprocess.run(["git","-C",directory,"fetch","-q","--depth=1","origin",commit],check=True)
            subprocess.run(["git","-C",directory,"checkout","-q","--detach",commit],check=True)
        head=subprocess.check_output(["git","-C",directory,"rev-parse","HEAD"],text=True).strip()
        if head!=commit:
            raise RuntimeError(f"{name} at {head}, expected {commit}")
        print(name,head)

if __name__=="__main__":
    fetch()
