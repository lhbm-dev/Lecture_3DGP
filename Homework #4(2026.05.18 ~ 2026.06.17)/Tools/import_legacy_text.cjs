// Rebuild HW4 title/menu meshes from the original HW3 geometry (no textures).
const fs = require("node:fs");
const path = require("node:path");
const { execFileSync } = require("node:child_process");

const ROOT = path.resolve(__dirname, "../..");
const OUTPUT = path.resolve(__dirname, "../Resources");
const SOURCE = "5ef45fb97bc7674cd331f7e3bbf161fd27978716";
const SOURCE_DIR = "Homework #3(2026.05.18 ~ 2026.06.08)/Resources/Meshes";
const labels = [
    ["3D_GAME_PROGRAMMING_1", "TitleText", [0.63, 0.85, 1.00]],
    ["LEE_HYEOUN_BEOM", "NameText", [1.00, 0.78, 0.38]],
    ["TUTORIAL", "TutorialText", [0.72, 0.88, 1.00]],
    ["LEVEL_1", "Level1Text", [0.72, 0.88, 1.00]],
    ["LEVEL_2", "Level2Text", [0.72, 0.88, 1.00]],
    ["LEVEL_3", "Level3Text", [0.72, 0.88, 1.00]],
    ["START", "StartText", [1.00, 0.78, 0.38]],
    ["END", "EndText", [0.78, 0.82, 0.88]],
];

function token(s) {
    const value = Buffer.from(s);
    if (value.length > 255) throw new Error("Asset token is too long");
    return Buffer.concat([Buffer.from([value.length]), value]);
}

function numbers(items, isInteger = false) {
    const output = Buffer.alloc(items.length * 4);
    items.forEach((value, i) => {
        if (isInteger) output.writeUInt32LE(value, i * 4);
        else output.writeFloatLE(value, i * 4);
    });
    return output;
}

function readMesh(blob, expectedName) {
    let cursor = 0;
    function readToken() {
        const count = blob.readUInt8(cursor++);
        const value = blob.toString("utf8", cursor, cursor + count);
        cursor += count;
        return value;
    }
    function expect(tag) {
        const actual = readToken();
        if (tag !== actual) throw new Error("Expected " + tag + ", got " + actual);
    }
    function uint() {
        const value = blob.readUInt32LE(cursor);
        cursor += 4;
        return value;
    }
    function floats(count) {
        return Array.from({ length: count }, () => {
            const value = blob.readFloatLE(cursor);
            cursor += 4;
            if (!Number.isFinite(value)) throw new Error("Invalid vertex value");
            return value;
        });
    }
    expect("<Mesh>:");
    const count = uint();
    expect(expectedName);
    expect("<Bounds>:");
    floats(6);
    expect("<Positions>:");
    if (uint() !== count) throw new Error("Position count mismatch");
    const positions = Array.from({ length: count }, () => floats(3));
    expect("<Colors>:");
    floats(uint() * 4);
    expect("<Normals>:");
    if (uint() !== count) throw new Error("Normal count mismatch");
    const normals = Array.from({ length: count }, () => floats(3));
    expect("<TextureCoords>:");
    floats(uint() * 2); // The HW4 output deliberately excludes UVs.
    expect("<Indices>:");
    const indices = Array.from({ length: uint() }, uint);
    expect("</Mesh>");
    if (!indices.length || indices.length % 3 || indices.some(i => i >= count) || cursor !== blob.length) {
        throw new Error("Invalid triangle list");
    }
    return { positions, normals, indices };
}

function bounds(positions) {
    const min = [Infinity, Infinity, Infinity];
    const max = [-Infinity, -Infinity, -Infinity];
    for (const point of positions) {
        point.forEach((value, i) => {
            min[i] = Math.min(min[i], value);
            max[i] = Math.max(max[i], value);
        });
    }
    return { center: min.map((value, i) => (value + max[i]) / 2),
             extents: min.map((value, i) => (max[i] - value) / 2) };
}

function meshBuffer(name, mesh) {
    const { positions, normals, indices } = mesh;
    const box = bounds(positions);
    return Buffer.concat([
        token("<Mesh>:"), numbers([positions.length], true), token(name),
        token("<Bounds>:"), numbers([...box.center, ...box.extents]),
        token("<Positions>:"), numbers([positions.length], true), numbers(positions.flat()),
        token("<Colors>:"), numbers([0], true),
        token("<Normals>:"), numbers([normals.length], true), numbers(normals.flat()),
        token("<TextureCoords>:"), numbers([0], true),
        token("<Indices>:"), numbers([indices.length], true), numbers(indices, true), token("</Mesh>"),
    ]);
}

function materialBuffer(color) {
    const emissive = color.map(value => value * 0.055);
    return Buffer.concat([
        token("<Material>:"), token("<AlbedoColor>:"), numbers([...color, 1]),
        token("<EmissiveColor>:"), numbers([...emissive, 1]),
        token("<Shader>:"), Buffer.from("!Resources/Shaders/Text.hlsl"),
    ]);
}

// Weld only for connectivity. Keep the exported per-face normals and indexed triangles.
function splitName(mesh, count) {
    const parent = mesh.positions.map((_, index) => index);
    function root(i) {
        while (parent[i] !== i) {
            parent[i] = parent[parent[i]];
            i = parent[i];
        }
        return i;
    }
    function unite(a, b) {
        parent[root(a)] = root(b);
    }

    const welded = new Map();
    mesh.positions.forEach((point, i) => {
        const key = point.map(value => Math.round(value * 1e5)).join(",");
        if (welded.has(key)) unite(i, welded.get(key));
        else welded.set(key, i);
    });
    for (let k = 0; k < mesh.indices.length; k += 3) {
        unite(mesh.indices[k], mesh.indices[k + 1]);
        unite(mesh.indices[k], mesh.indices[k + 2]);
    }

    const components = new Map();
    for (const i of mesh.indices) {
        const key = root(i);
        if (!components.has(key)) components.set(key, []);
        components.get(key).push(i);
    }
    const pieces = [...components.values()].sort((a, b) => {
        const x = list => bounds(list.map(i => mesh.positions[i])).center[0];
        return x(a) - x(b);
    });
    if (pieces.length < count) throw new Error("Not enough independent name geometry");
    const groups = Array.from({ length: count }, () => []);
    pieces.forEach((piece, i) => {
        const group = groups[Math.floor(i * count / pieces.length)];
        for (const index of piece) group.push(index);
    });
    return groups.map(group => {
        const positions = [];
        const normals = [];
        const remap = new Map();
        const indices = group.map(i => {
            if (!remap.has(i)) {
                remap.set(i, positions.length);
                positions.push(mesh.positions[i]);
                normals.push(mesh.normals[i]);
            }
            return remap.get(i);
        });
        return { positions, normals, indices };
    });
}

const outputs = new Map();
for (const [source, target, color] of labels) {
    const blob = execFileSync("git", [
        "-c", "safe.directory=" + ROOT.replaceAll("\\", "/"),
        "-C", ROOT, "show", SOURCE + ":" + SOURCE_DIR + "/" + source + ".bin",
    ]);
    const mesh = readMesh(blob, source);
    const center = bounds(mesh.positions).center;
    // Keep the native aspect ratio; only recenter each glyph sequence for HW4.
    mesh.positions = mesh.positions.map(point => point.map((value, i) => value - center[i]));
    outputs.set("Meshes/" + target + ".bin", meshBuffer(target, mesh));
    outputs.set("Materials/" + target + ".bin", materialBuffer(color));
    if (target === "NameText") {
        const shards = splitName(mesh, 8);
        if (shards.reduce((n, shard) => n + shard.indices.length, 0) !== mesh.indices.length) {
            throw new Error("Name shards do not cover the entire mesh");
        }
        shards.forEach((shard, i) => {
            const name = "NameShard" + i;
            outputs.set("Meshes/" + name + ".bin", meshBuffer(name, shard));
            outputs.set("Materials/" + name + ".bin", materialBuffer(color));
        });
    }
}
for (const [file, bytes] of outputs) fs.writeFileSync(path.join(OUTPUT, file), bytes);
