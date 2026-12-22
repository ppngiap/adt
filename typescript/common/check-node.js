// Says so if this Node.js is too old to run the .ts files as they are.
const [major, minor] = process.versions.node.split(".").map(Number);
if (major < 22 || (major === 22 && minor < 18) || major === 23) {
  console.error(
    `The ADTs need Node.js 24 or later, or 22.18; this is ${process.version} (${process.execPath}).`,
  );
  process.exit(1);
}
