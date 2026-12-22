// Says so if this Node.js is too old for the tests.
const [major] = process.versions.node.split(".").map(Number);
if (major < 22) {
  console.error(
    `The ADTs need Node.js 22 or later; this is ${process.version} (${process.execPath}).`,
  );
  process.exit(1);
}
