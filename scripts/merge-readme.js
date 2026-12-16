/**
 * merge-readme.js
 *
 * Custom Git merge driver for README.md (`merge=readme` in .gitattributes).
 * Invoked by Git as: node scripts/merge-readme.js %O %A %B
 * Performs a conflict-free 3-way merge of Overview topics, descriptions,
 * counts, and Problem Catalog rows, writing the clean LF result to %A.
 */

const fs = require('fs');
const { parseExistingReadme } = require('./update-readme');

function readFileSafe(filePath) {
  if (!filePath || !fs.existsSync(filePath)) return '';
  let content = fs.readFileSync(filePath, 'utf8');
  if (content.charCodeAt(0) === 0xfeff) {
    content = content.slice(1);
  }
  return content;
}

function parseOverviewCounts(readmeText) {
  const counts = new Map();
  if (!readmeText) return counts;

  let inOverview = false;
  for (const line of readmeText.split(/\r?\n/)) {
    const trimmed = line.trim();
    if (/^##\s*📁\s*Repository Overview/i.test(trimmed)) {
      inOverview = true;
      continue;
    }
    if (inOverview) {
      const rowMatch = line.match(/^\|\s*\[([^\]]+)\]\((.+?)\)\s*\|\s*([^|]+)\s*\|\s*([^|]+)\s*\|$/);
      if (rowMatch) {
        const folderName = decodeURIComponent(rowMatch[2].trim().replace(/^\.\//, ''));
        const countNum = parseInt(rowMatch[3].trim(), 10);
        if (!Number.isNaN(countNum)) {
          counts.set(folderName, countNum);
        }
        continue;
      }
      if (/^##\s/.test(trimmed) || trimmed === '---') {
        inOverview = false;
      }
    }
  }
  return counts;
}

function preferRow(rowA, rowB) {
  if (!rowA) return rowB;
  if (!rowB) return rowA;
  const hasUrlA = /\]\(https?:\/\//i.test(rowA);
  const hasUrlB = /\]\(https?:\/\//i.test(rowB);
  if (hasUrlA && !hasUrlB) return rowA;
  if (hasUrlB && !hasUrlA) return rowB;
  return rowA;
}

function preferHeader(headerA, headerB) {
  if (!headerA) return headerB;
  if (!headerB) return headerA;
  const genericA = headerA.includes('### 📁 ');
  const genericB = headerB.includes('### 📁 ');
  if (!genericA && genericB) return headerA;
  if (genericA && !genericB) return headerB;
  return headerA;
}

function preferDesc(descA, descB, topic) {
  if (!descA) return descB;
  if (!descB) return descA;
  const generic = `${topic} practice problems`;
  if (descA !== generic && descB === generic) return descA;
  if (descB !== generic && descA === generic) return descB;
  return descA;
}

function mergeThreeWay(baseText, oursText, theirsText) {
  // Fast paths if one side is empty
  if (!oursText.trim() && theirsText.trim()) return theirsText.replace(/\r\n/g, '\n');
  if (!theirsText.trim() && oursText.trim()) return oursText.replace(/\r\n/g, '\n');

  const O = parseExistingReadme(baseText);
  const A = parseExistingReadme(oursText);
  const B = parseExistingReadme(theirsText);

  const countsO = parseOverviewCounts(baseText);
  const countsA = parseOverviewCounts(oursText);
  const countsB = parseOverviewCounts(theirsText);

  // If neither looks like our structured README, fall back cleanly to ours
  if (countsA.size === 0 && countsB.size === 0 && A.catalogRows.size === 0 && B.catalogRows.size === 0) {
    return oursText.replace(/\r\n/g, '\n');
  }

  // Merge topic list (preserve A's order, then B's additions)
  const orderedTopics = [];
  const seenTopics = new Set();
  const addTopic = t => {
    if (!seenTopics.has(t)) {
      seenTopics.add(t);
      orderedTopics.push(t);
    }
  };

  for (const t of A.overviewOrder) {
    // Keep if still in B or newly added relative to O
    if (B.overviewDescs.has(t) || !O.overviewDescs.has(t)) addTopic(t);
  }
  for (const t of B.overviewOrder) {
    if (A.overviewDescs.has(t) || !O.overviewDescs.has(t)) addTopic(t);
  }
  for (const t of A.catalogRows.keys()) addTopic(t);
  for (const t of B.catalogRows.keys()) addTopic(t);

  // Merge catalog rows per topic (3-way set merge)
  const mergedCatalog = new Map();
  const mergedCounts = new Map();
  const baseHasOverview = countsO.size > 0;

  for (const topic of orderedTopics) {
    const rowsO = O.catalogRows.get(topic) || new Map();
    const rowsA = A.catalogRows.get(topic) || new Map();
    const rowsB = B.catalogRows.get(topic) || new Map();

    const topicRows = new Map();
    for (const [fileName, rowA] of rowsA.entries()) {
      if (rowsB.has(fileName)) {
        topicRows.set(fileName, preferRow(rowA, rowsB.get(fileName)));
      } else if (!rowsO.has(fileName)) {
        // Added in A
        topicRows.set(fileName, rowA);
      }
    }
    for (const [fileName, rowB] of rowsB.entries()) {
      if (!topicRows.has(fileName) && !rowsO.has(fileName)) {
        // Added in B
        topicRows.set(fileName, rowB);
      }
    }
    mergedCatalog.set(topic, topicRows);

    const cO = countsO.get(topic) || 0;
    const cA = countsA.get(topic) || 0;
    const cB = countsB.get(topic) || 0;
    const deltaCount = baseHasOverview
      ? Math.max(0, cO + (cA - cO) + (cB - cO))
      : Math.max(cA, cB);

    mergedCounts.set(topic, Math.max(topicRows.size, deltaCount));
  }

  // Filter out 0-count topics that have no catalog rows (e.g. stale empty rows)
  const activeTopics = orderedTopics.filter(
    t => (mergedCounts.get(t) || 0) > 0 || (mergedCatalog.get(t) && mergedCatalog.get(t).size > 0)
  );

  let totalSolved = 0;
  for (const t of activeTopics) {
    totalSolved += mergedCounts.get(t) || 0;
  }
  const totalTopics = activeTopics.length;

  const lines = [];
  lines.push('# Codeforces Problem Solutions');
  lines.push('');
  lines.push('<!-- BADGES:START -->');
  lines.push(`[![Problems Solved](https://img.shields.io/badge/Problems%20Solved-${totalSolved}-brightgreen?style=flat-square&logo=codeforces)](./README.md)`);
  lines.push(`[![Topics](https://img.shields.io/badge/Topics-${totalTopics}-blue?style=flat-square)](./README.md)`);
  lines.push(`[![Last Updated](https://img.shields.io/github/last-commit/Akash4406pal/Codeforces?style=flat-square&color=orange&label=Last%20Updated)](./README.md)`);
  lines.push('<!-- BADGES:END -->');
  lines.push('');
  lines.push('A curated repository of solutions to Codeforces group contests and practice problem sets, organized by algorithmic topic and data structure.');
  lines.push('');
  lines.push('---');
  lines.push('');
  lines.push('## 📁 Repository Overview');
  lines.push('');
  lines.push('| Topic / Folder | Count | Description |');
  lines.push('| :--- | :---: | :--- |');

  for (const topic of activeTopics) {
    const count = mergedCounts.get(topic) || 0;
    const encodedPath = './' + encodeURIComponent(topic).replace(/%2F/g, '/');
    const desc = preferDesc(A.overviewDescs.get(topic), B.overviewDescs.get(topic), topic) || `${topic} practice problems`;
    lines.push(`| [${topic}](${encodedPath}) | ${count} | ${desc} |`);
  }
  lines.push(`| **Total** | **${totalSolved}** | **All Categories Combined** |`);
  lines.push('');
  lines.push('---');
  lines.push('');
  lines.push('## 📚 Problem Catalog');

  for (const topic of activeTopics) {
    const topicRows = mergedCatalog.get(topic);
    if (!topicRows || topicRows.size === 0) continue;

    const header = preferHeader(A.catalogHeaders.get(topic), B.catalogHeaders.get(topic)) || `### 📁 ${topic}`;
    lines.push('');
    lines.push(header);
    lines.push('| Problem | File | Codeforces Link |');
    lines.push('| :--- | :--- | :--- |');
    for (const row of topicRows.values()) {
      lines.push(row);
    }
  }

  lines.push('');
  lines.push('---');
  lines.push('');
  lines.push('## 🛠️ Competitive Programming Helper (CPH) Integration');
  lines.push('');
  lines.push('This repository is configured with [Competitive Programming Helper (cph)](https://marketplace.visualstudio.com/items?itemName=DivyanshuAgrawal.competitive-programming-helper).');
  lines.push('All test case definitions (`.prob` files) in `.cph/` are linked directly to the relocated files, so you can open any solution file and test it immediately within VS Code.');
  lines.push('');

  return lines.join('\n');
}

if (require.main === module) {
  const [, , basePath, oursPath, theirsPath] = process.argv;
  if (!oursPath || !theirsPath) {
    console.error('Usage: node scripts/merge-readme.js <base> <ours> <theirs>');
    process.exit(1);
  }
  const baseText = readFileSafe(basePath);
  const oursText = readFileSafe(oursPath);
  const theirsText = readFileSafe(theirsPath);
  const merged = mergeThreeWay(baseText, oursText, theirsText);
  fs.writeFileSync(oursPath, merged, { encoding: 'utf8' });
  process.exit(0);
}

module.exports = { mergeThreeWay };
