#!/usr/bin/env python3
"""Convert a small OSM XML extract into DeltaRescue's directed edge CSV.

This is a topology importer, not a routing engine. It keeps drivable highway
ways, splits them into directed segments, and assigns illustrative capacities
and travel-time costs. OSM node IDs are remapped to compact 0..N-1 indices.
"""
import argparse, csv, math, xml.etree.ElementTree as ET
from pathlib import Path

DRIVABLE = {"motorway","trunk","primary","secondary","tertiary","unclassified",
            "residential","living_street","service"}
CAPACITY = {"motorway":30,"trunk":24,"primary":18,"secondary":14,
            "tertiary":10,"unclassified":8,"residential":8,"living_street":5,"service":4}

def haversine(a,b):
    lat1,lon1=a; lat2,lon2=b
    r=6371.0
    p1,p2=math.radians(lat1),math.radians(lat2)
    dp=math.radians(lat2-lat1); dl=math.radians(lon2-lon1)
    x=math.sin(dp/2)**2+math.cos(p1)*math.cos(p2)*math.sin(dl/2)**2
    return 2*r*math.asin(math.sqrt(x))

def convert(source, output):
    tree=ET.parse(source); root=tree.getroot()
    coords={e.attrib["id"]:(float(e.attrib["lat"]),float(e.attrib["lon"]))
            for e in root.findall("node")}
    ways=[]
    for way in root.findall("way"):
        tags={t.attrib.get("k"):t.attrib.get("v") for t in way.findall("tag")}
        highway=tags.get("highway")
        if highway not in DRIVABLE or tags.get("access") in {"no","private"}:
            continue
        refs=[n.attrib["ref"] for n in way.findall("nd")]
        oneway=tags.get("oneway") in {"yes","1","true"}
        ways.append((refs,highway,oneway))
    used=[]
    for refs,_,_ in ways:
        used.extend(n for n in refs if n in coords)
    ids=sorted(set(used),key=lambda x:int(x) if x.isdigit() else x)
    index={osm_id:i for i,osm_id in enumerate(ids)}
    rows=[]; edge_id=1000
    for refs,kind,oneway in ways:
        valid=[n for n in refs if n in index]
        for a,b in zip(valid,valid[1:]):
            km=haversine(coords[a],coords[b])
            # Approximate minutes at class-level speeds; scaled to integer units.
            speed={"motorway":90,"trunk":70,"primary":50,"secondary":40,
                   "tertiary":30}.get(kind,25)
            cost=max(1,round((km/max(speed,1))*60*10))
            cap=CAPACITY[kind]
            rows.append((index[a],index[b],cap,cost,edge_id)); edge_id+=1
            if not oneway:
                rows.append((index[b],index[a],cap,cost,edge_id)); edge_id+=1
    if len(ids)>256:
        raise SystemExit(f"Extract has {len(ids)} road nodes; C engine limit is 256. Clip the extract.")
    with open(output,"w",newline="",encoding="utf-8") as f:
        w=csv.writer(f); w.writerow(["from","to","capacity","cost","edge_id"]); w.writerows(rows)
    meta={"node_count":len(ids),"directed_edge_count":len(rows),
          "coordinates":[{"index":index[k],"osm_node_id":k,"lat":coords[k][0],"lon":coords[k][1]} for k in ids]}
    Path(str(output)+".nodes.json").write_text(__import__("json").dumps(meta,indent=2),encoding="utf-8")
    print(f"Converted {len(ids)} nodes and {len(rows)} directed road segments -> {output}")
    print(f"Coordinate metadata -> {output}.nodes.json")

if __name__=="__main__":
    ap=argparse.ArgumentParser()
    ap.add_argument("input",help="OSM XML (.osm) file")
    ap.add_argument("output",help="output edge CSV")
    a=ap.parse_args(); convert(a.input,a.output)
