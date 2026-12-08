import { copyFile, mkdir } from "node:fs/promises";
import { dirname, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import { build } from "esbuild-wasm";

const projectRoot = resolve(dirname(fileURLToPath(import.meta.url)), "..");
const outputDirectory = resolve(projectRoot, "dist");
await mkdir(outputDirectory, { recursive: true });

await build({
  absWorkingDir: projectRoot,
  entryPoints: ["src/app.ts"],
  bundle: true,
  platform: "browser",
  format: "iife",
  target: "es2020",
  outfile: "dist/app.bundle.js"
});

await Promise.all([
  copyFile(resolve(projectRoot, "src/index.html"), resolve(outputDirectory, "index.html")),
  copyFile(resolve(projectRoot, "src/styles.css"), resolve(outputDirectory, "styles.css"))
]);
console.log("Static app built in dist/. Open dist/index.html.");
