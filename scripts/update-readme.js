const fs = require('fs');
const path = require('path');

const ROOT_DIR = path.resolve(__dirname, '..');
const README_PATH = path.join(ROOT_DIR, 'README.md');
const CPH_DIR = path.join(ROOT_DIR, '.cph');

// Directories to ignore when scanning for problem solutions
const IGNORED_DIRS = new Set([
  '.git',
  '.github',
  '.cph',
  '.vscode',
  '.idea',
  'scripts',
  'node_modules'
]);

const TOPIC_DEFAULTS = {
  'Prefixes': { emoji: '🎯', desc: 'Prefix Sums & Contribution technique' },
  'Safari': { emoji: '🧭', desc: 'Warmup contest problem set' },
  'Backtracking': { emoji: '🔄', desc: 'Recursion, pathfinding, permutations & subproblems' },
  'Binary Search': { emoji: '🔍', desc: 'Binary search variants, range queries & optimization' },
  'Linked List': { emoji: '🔗', desc: 'Singly linked lists, traversals & intersections' },
  'Sliding Window and Two Pointers': { emoji: '🪟', desc: 'Subarray constraints, window expansion & shrinkage' },
  'Sets and Maps': { emoji: '🗺️', desc: 'Frequency maps, set lookups & intersections' },
  'Time and Space Complexity': { emoji: '⏳', desc: 'Math formulas, prime checks & time bounds' },
  'Contest IV': { emoji: '🏆', desc: 'Contest IV practice problems' },
  'Contest II': { emoji: '🏆', desc: 'Contest II practice problems' },
  'Arrays': { emoji: '📦', desc: 'Array fundamentals & pair sums' },
  'Introduction to C++': { emoji: '💻', desc: 'Basic I/O and number manipulation' },
  'Codeforces Rounds': { emoji: '🌐', desc: 'Standard Codeforces Div. 2 contest problems' }
};

const FALLBACK_PROBLEMS = {
  'Binary Search/x.cpp': {
    name: 'Lower Bound Search',
    link: 'Binary search lower bound implementation'
  },
  'Codeforces Rounds/c.cpp': {
    name: 'Watermelon (4A)',
    link: '[Codeforces 4A](https://codeforces.com/problemset/problem/4/A)'
  }
};

function getFilesByTopic() {
  const entries = fs.readdirSync(ROOT_DIR, { withFileTypes: true });
  const topics = new Map();

  for (const entry of entries) {
    if (!entry.isDirectory() || IGNORED_DIRS.has(entry.name) || entry.name.startsWith('.')) {
      continue;
    }

    const folderPath = path.join(ROOT_DIR, entry.name);
    try {
      const files = fs.readdirSync(folderPath)
        .filter(f => /\.(cpp|cc|cxx|py|java)$/i.test(f))
        .sort((a, b) => a.localeCompare(b));
      topics.set(entry.name, files);
    } catch (err) {
      console.warn(`Could not read directory ${entry.name}:`, err.message);
    }
  }

  return topics;
}

function getFileCountByTopic() {
  const topics = getFilesByTopic();
  const counts = new Map();
  for (const [topic, files] of topics.entries()) {
    counts.set(topic, files.length);
  }
  return counts;
}

function readTextSafe(filePath) {
  if (!fs.existsSync(filePath)) return '';
  let buffer = fs.readFileSync(filePath);

  if (buffer.length >= 2 && buffer[0] === 0xff && buffer[1] === 0xfe) {
    if (buffer.length >= 4 && buffer[3] !== 0x00) {
      buffer = buffer.slice(2);
    } else {
      return buffer.slice(2).toString('utf16le');
    }
  }

  if (buffer.length >= 3 && buffer[0] === 0xef && buffer[1] === 0xbb && buffer[2] === 0xbf) {
    buffer = buffer.slice(3);
  }

  let content = buffer.toString('utf8');
  if (content.charCodeAt(0) === 0xfeff) {
    content = content.slice(1);
  }
  return content;
}

function loadCphMetadata() {
  const metadataByFile = new Map();
  if (!fs.existsSync(CPH_DIR)) return metadataByFile;

  for (const entry of fs.readdirSync(CPH_DIR)) {
    if (!entry.endsWith('.prob')) continue;
    try {
      const raw = readTextSafe(path.join(CPH_DIR, entry));
      const data = JSON.parse(raw);
      if (data && data.srcPath) {
        const folder = path.basename(path.dirname(data.srcPath));
        const fileName = path.basename(data.srcPath);
        metadataByFile.set(`${folder}/${fileName}`, data);
      }
    } catch {
      // Ignore malformed .prob files
    }
  }
  return metadataByFile;
}

function formatCatalogRow(folder, fileName, cphMeta) {
  const encodedFolder = encodeURIComponent(folder).replace(/%2F/g, '/');
  const key = `${folder}/${fileName}`;

  if (cphMeta) {
    const probName = cphMeta.name || fileName.replace(/\.(cpp|cc|cxx|py|java)$/i, '');
    const probUrl = cphMeta.url || '';
    const letterMatch = probName.match(/^([A-Za-z0-9]+)\./);
    const linkLabel = letterMatch ? `Codeforces Problem ${letterMatch[1]}` : (probName || 'Codeforces Link');
    const linkCol = probUrl ? `[${linkLabel}](${probUrl})` : 'Practice Problem';
    return `| **${probName}** | [\`${fileName}\`](./${encodedFolder}/${fileName}) | ${linkCol} |`;
  }

  if (FALLBACK_PROBLEMS[key]) {
    const fb = FALLBACK_PROBLEMS[key];
    return `| **${fb.name}** | [\`${fileName}\`](./${encodedFolder}/${fileName}) | ${fb.link} |`;
  }

  const baseName = fileName.replace(/\.(cpp|cc|cxx|py|java)$/i, '');
  const parts = baseName.match(/^([A-Za-z0-9]+)_(.+)$/);
  const title = parts ? `${parts[1]}. ${parts[2].replace(/_/g, ' ')}` : baseName.replace(/_/g, ' ');
  return `| **${title}** | [\`${fileName}\`](./${encodedFolder}/${fileName}) | Practice Problem |`;
}

function parseExistingReadme(readmeText) {
  const overviewOrder = [];
  const overviewDescs = new Map();
  const catalogHeaders = new Map();
  const catalogRows = new Map(); // folder -> Map(fileName -> rowLine)

  if (!readmeText) {
    return { overviewOrder, overviewDescs, catalogHeaders, catalogRows };
  }

  const lines = readmeText.split(/\r?\n/);
  let inOverviewTable = false;
  let currentCatalogFolder = null;

  for (const line of lines) {
    const trimmed = line.trim();

    if (/^##\s*📁\s*Repository Overview/i.test(trimmed)) {
      inOverviewTable = true;
      currentCatalogFolder = null;
      continue;
    }

    if (inOverviewTable) {
      const rowMatch = line.match(/^\|\s*\[([^\]]+)\]\((.+?)\)\s*\|\s*([^|]+)\s*\|\s*([^|]+)\s*\|$/);
      if (rowMatch) {
        const linkTarget = rowMatch[2].trim();
        const folderName = decodeURIComponent(linkTarget.replace(/^\.\//, ''));
        const desc = rowMatch[4].trim();
        if (!overviewDescs.has(folderName)) {
          overviewOrder.push(folderName);
        }
        overviewDescs.set(folderName, desc);
        continue;
      }
      if (/^##\s/.test(trimmed) || trimmed === '---') {
        inOverviewTable = false;
      }
    }

    if (/^###\s+/.test(trimmed)) {
      const headerText = trimmed.replace(/^###\s+/, '').trim();
      // Extract folder name by stripping leading emoji/symbol token if present
      const stripped = headerText.replace(/^[^\w\s]+\s*/, '').trim();
      currentCatalogFolder = stripped || headerText;
      catalogHeaders.set(currentCatalogFolder, trimmed);
      if (!catalogRows.has(currentCatalogFolder)) {
        catalogRows.set(currentCatalogFolder, new Map());
      }
      continue;
    }

    if (/^##\s/.test(trimmed)) {
      currentCatalogFolder = null;
      continue;
    }

    if (currentCatalogFolder) {
      const fileMatch = line.match(/\[\`([^`]+)\`\]\(\.\/(.+?)\/([^/]+)\)\s*\|/);
      if (fileMatch) {
        const fileName = fileMatch[1].trim();
        const folderFromLink = decodeURIComponent(fileMatch[2].trim());
        const targetFolder = folderFromLink || currentCatalogFolder;
        if (!catalogRows.has(targetFolder)) {
          catalogRows.set(targetFolder, new Map());
        }
        if (catalogHeaders.has(currentCatalogFolder) && targetFolder !== currentCatalogFolder) {
          catalogHeaders.set(targetFolder, catalogHeaders.get(currentCatalogFolder));
        }
        catalogRows.get(targetFolder).set(fileName, line.trim());
      }
    }
  }

  return { overviewOrder, overviewDescs, catalogHeaders, catalogRows };
}

function buildReadmeContent(topicsMap, existingParsed, cphMetadata) {
  let totalSolved = 0;
  for (const files of topicsMap.values()) {
    totalSolved += files.length;
  }
  const totalTopics = topicsMap.size;

  // Determine ordered list of existing topics on disk:
  // preserve existing overview order, then append any new folders alphabetically
  const defaultOrder = Object.keys(TOPIC_DEFAULTS);
  const seedOrder = existingParsed.overviewOrder.length > 0 ? existingParsed.overviewOrder : defaultOrder;
  const orderedTopics = [];
  const seen = new Set();

  for (const topic of seedOrder) {
    if (topicsMap.has(topic) && !seen.has(topic)) {
      orderedTopics.push(topic);
      seen.add(topic);
    }
  }
  for (const topic of Array.from(topicsMap.keys()).sort((a, b) => a.localeCompare(b))) {
    if (!seen.has(topic)) {
      orderedTopics.push(topic);
      seen.add(topic);
    }
  }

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

  for (const topic of orderedTopics) {
    const count = topicsMap.get(topic).length;
    const encodedPath = './' + encodeURIComponent(topic).replace(/%2F/g, '/');
    const desc =
      existingParsed.overviewDescs.get(topic) ||
      (TOPIC_DEFAULTS[topic] && TOPIC_DEFAULTS[topic].desc) ||
      `${topic} practice problems`;
    lines.push(`| [${topic}](${encodedPath}) | ${count} | ${desc} |`);
  }
  lines.push(`| **Total** | **${totalSolved}** | **All Categories Combined** |`);
  lines.push('');
  lines.push('---');
  lines.push('');
  lines.push('## 📚 Problem Catalog');

  for (const topic of orderedTopics) {
    const filesOnDisk = topicsMap.get(topic);
    if (filesOnDisk.length === 0) continue;

    const defaultEmoji = (TOPIC_DEFAULTS[topic] && TOPIC_DEFAULTS[topic].emoji) || '📁';
    const header = existingParsed.catalogHeaders.get(topic) || `### ${defaultEmoji} ${topic}`;
    const existingRows = existingParsed.catalogRows.get(topic) || new Map();

    lines.push('');
    lines.push(header);
    lines.push('| Problem | File | Codeforces Link |');
    lines.push('| :--- | :--- | :--- |');

    const filesOnDiskSet = new Set(filesOnDisk);
    const addedFiles = new Set();

    // Keep existing row ordering for files that still exist on disk
    for (const [fileName, rowLine] of existingRows.entries()) {
      if (filesOnDiskSet.has(fileName) && !addedFiles.has(fileName)) {
        lines.push(rowLine);
        addedFiles.add(fileName);
      }
    }

    // Append any new files on disk not yet in catalog
    for (const fileName of filesOnDisk) {
      if (!addedFiles.has(fileName)) {
        const meta = cphMetadata.get(`${topic}/${fileName}`);
        lines.push(formatCatalogRow(topic, fileName, meta));
        addedFiles.add(fileName);
      }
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

function updateReadme() {
  const topicsMap = getFilesByTopic();
  let totalSolved = 0;
  for (const files of topicsMap.values()) {
    totalSolved += files.length;
  }
  const totalTopics = topicsMap.size;

  console.log(`📊 Discovered ${totalTopics} topics with ${totalSolved} total solved problems:`);
  for (const [topic, files] of topicsMap.entries()) {
    console.log(`   - ${topic}: ${files.length}`);
  }

  const currentReadme = readTextSafe(README_PATH);
  const existingParsed = parseExistingReadme(currentReadme);
  const cphMetadata = loadCphMetadata();
  const finalContent = buildReadmeContent(topicsMap, existingParsed, cphMetadata);

  const normalizedCurrent = currentReadme.replace(/\r\n/g, '\n');
  if (normalizedCurrent === finalContent) {
    console.log(`✅ README.md is already up to date! (Total: ${totalSolved})`);
    return;
  }

  fs.writeFileSync(README_PATH, finalContent, { encoding: 'utf8' });
  console.log(`✅ README.md successfully updated in clean UTF-8 format! (Total: ${totalSolved})`);
}

if (require.main === module) {
  updateReadme();
}

module.exports = {
  updateReadme,
  parseExistingReadme,
  buildReadmeContent,
  getFilesByTopic,
  loadCphMetadata
};
