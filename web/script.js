// The browser talks to the local C++ API. No sample or fabricated result data is used.
const form = document.querySelector("#search-form");
const input = document.querySelector("#query");
const suggestionBox = document.querySelector("#suggestions");
const resultList = document.querySelector("#results");
const resultCount = document.querySelector("#result-count");

let searchRequest = null;
let suggestionRequest = null;
let suggestionTimer = null;
let searchSequence = 0;

function appendHighlightedSnippet(target, snippet, query) {
  const terms = [...new Set(query.toLowerCase().split(/[^a-z0-9]+/).filter(Boolean))]
    .sort((left, right) => right.length - left.length);
  if (!terms.length) {
    target.textContent = snippet;
    return;
  }

  const lowerSnippet = snippet.toLowerCase();
  let cursor = 0;
  while (cursor < snippet.length) {
    let bestPosition = -1;
    let bestTerm = "";
    for (const term of terms) {
      const found = lowerSnippet.indexOf(term, cursor);
      if (found !== -1 && (bestPosition === -1 || found < bestPosition ||
          (found === bestPosition && term.length > bestTerm.length))) {
        bestPosition = found;
        bestTerm = term;
      }
    }
    if (bestPosition === -1) {
      target.append(document.createTextNode(snippet.slice(cursor)));
      break;
    }
    if (bestPosition > cursor) {
      target.append(document.createTextNode(snippet.slice(cursor, bestPosition)));
    }
    const mark = document.createElement("mark");
    mark.textContent = snippet.slice(bestPosition, bestPosition + bestTerm.length);
    target.append(mark);
    cursor = bestPosition + bestTerm.length;
  }
}

// Use DOM text nodes for all API-provided values; document text is never treated as HTML.
function renderResults(results, query) {
  resultCount.textContent = String(results.length).padStart(2, "0");
  resultList.replaceChildren();

  if (!results.length) {
    const state = document.createElement("div");
    state.className = "empty-state";
    const title = document.createElement("strong");
    title.textContent = query ? "No matching legal documents" : "Search the legal documents";
    state.append(title, document.createTextNode(query
      ? "Try another legal topic, provision, or keyword."
      : "Enter a query above to search the Pakistan legal document collection."));
    resultList.append(state);
    return;
  }

  for (const result of results) {
    const card = document.createElement("article");
    card.className = "result-card";

    const top = document.createElement("div");
    top.className = "card-top";
    const headingGroup = document.createElement("div");
    const title = document.createElement("h3");
    title.className = "document-title";
    title.textContent = result.filename;
    const source = document.createElement("span");
    source.className = "court-tag";
    source.textContent = "Pakistan legal document";
    headingGroup.append(title, source);

    const score = document.createElement("span");
    score.className = "score";
    score.textContent = `Score ${result.score}`;
    top.append(headingGroup, score);

    const meta = document.createElement("div");
    meta.className = "card-meta";
    const idLabel = document.createElement("span");
    idLabel.append(document.createTextNode("Document ID "));
    const idValue = document.createElement("strong");
    idValue.textContent = String(result.documentId);
    idLabel.append(idValue);
    meta.append(idLabel);

    const separator = document.createElement("i");
    separator.className = "meta-dot";
    separator.setAttribute("aria-hidden", "true");
    meta.append(separator);
    const rankLabel = document.createElement("span");
    rankLabel.textContent = "Ranked by matching term frequency";
    meta.append(rankLabel);

    const snippet = document.createElement("p");
    snippet.className = "snippet";
    appendHighlightedSnippet(snippet, result.snippet || "Snippet unavailable.", query);
    card.append(top, meta, snippet);
    resultList.append(card);
  }
}

async function runSearch(query) {
  const trimmedQuery = query.trim();
  const sequence = ++searchSequence;
  if (searchRequest) searchRequest.abort();
  searchRequest = new AbortController();

  if (!trimmedQuery) {
    renderResults([], "");
    return;
  }

  resultList.replaceChildren();
  const loading = document.createElement("div");
  loading.className = "empty-state";
  loading.textContent = "Searching the legal document collection…";
  resultList.append(loading);

  try {
    const params = new URLSearchParams({ q: trimmedQuery });
    const response = await fetch(`/api/search?${params}`, { signal: searchRequest.signal });
    const body = await response.json();
    if (!response.ok) throw new Error(body.error || "The search request failed.");
    if (sequence === searchSequence) renderResults(body.results || [], trimmedQuery);
  } catch (error) {
    if (error.name === "AbortError" || sequence !== searchSequence) return;
    const state = document.createElement("div");
    state.className = "empty-state";
    const title = document.createElement("strong");
    title.textContent = "Search service unavailable";
    state.append(title, document.createTextNode("Start the C++ server and reload this page."));
    resultCount.textContent = "00";
    resultList.replaceChildren(state);
  }
}

async function loadSuggestions() {
  const value = input.value.trim();
  if (!value || !/[a-z0-9]$/i.test(value)) {
    suggestionBox.hidden = true;
    input.setAttribute("aria-expanded", "false");
    return;
  }
  if (suggestionRequest) suggestionRequest.abort();
  suggestionRequest = new AbortController();
  try {
    const params = new URLSearchParams({ q: value });
    const response = await fetch(`/api/suggest?${params}`, { signal: suggestionRequest.signal });
    if (!response.ok) throw new Error("Suggestions unavailable");
    const body = await response.json();
    const suggestions = body.suggestions || [];
    suggestionBox.replaceChildren();
    if (!suggestions.length) {
      suggestionBox.hidden = true;
      input.setAttribute("aria-expanded", "false");
      return;
    }
    const label = document.createElement("div");
    label.className = "suggestion-label";
    label.textContent = "Suggested words";
    suggestionBox.append(label);
    for (const suggestion of suggestions) {
      const option = document.createElement("button");
      option.type = "button";
      option.className = "suggestion";
      option.setAttribute("role", "option");
      option.textContent = suggestion;
      suggestionBox.append(option);
    }
    suggestionBox.hidden = false;
    input.setAttribute("aria-expanded", "true");
  } catch (error) {
    if (error.name !== "AbortError") suggestionBox.hidden = true;
  }
}

form.addEventListener("submit", (event) => {
  event.preventDefault();
  runSearch(input.value);
  suggestionBox.hidden = true;
  input.setAttribute("aria-expanded", "false");
});
input.addEventListener("input", () => {
  clearTimeout(suggestionTimer);
  suggestionTimer = setTimeout(loadSuggestions, 180);
});
suggestionBox.addEventListener("click", (event) => {
  const option = event.target.closest(".suggestion");
  if (!option) return;
  const trailingPrefix = input.value.match(/\S*$/)?.[0] || "";
  input.value = input.value.slice(0, input.value.length - trailingPrefix.length) + option.textContent;
  suggestionBox.hidden = true;
  input.setAttribute("aria-expanded", "false");
  input.focus();
});
document.querySelectorAll(".query-chip").forEach((chip) => {
  chip.addEventListener("click", () => {
    input.value = chip.textContent;
    runSearch(input.value);
    input.focus();
  });
});
document.addEventListener("click", (event) => {
  if (!form.contains(event.target)) {
    suggestionBox.hidden = true;
    input.setAttribute("aria-expanded", "false");
  }
});

renderResults([], "");
