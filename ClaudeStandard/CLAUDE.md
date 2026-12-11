<!--
-- EPITECH PROJECT, 2026
-- CLAUDE.md
-- File description:
-- standard working rules for Claude on Epitech C++ projects
-->

# ClaudeStandard: how we work on Epitech C++ projects

This file is the shared standard for every Epitech project. It is imported from
each project's root `CLAUDE.md` with:

```markdown
@ClaudeStandard/CLAUDE.md
```

The project's own `CLAUDE.md` holds what is specific to the project: its
binaries and usage, its architecture and design (the specifics of its DFDs),
its input formats and its rules. This file holds everything else: the AI usage
policy, the workflow, the design documents (DFDs), the file tree, the
Makefile, the tooling, the coding style and the git conventions.

The project's `CLAUDE.md` is built from this standard. A divergence between the
two is a mistake unless the user marked it explicitly as a deliberate project
exception; Claude flags any unmarked divergence it notices.

Scope:
-   **Epitech projects only.** None of these rules (AI policy, Epitech headers,
    exit code 84, `StdEpitech.hpp`, ...) apply to other projects.
-   **C++ only, for now.** C, Python, Haskell or other languages may come later;
    the user will extend this standard when it happens. Until then, do not
    guess rules for other languages: ask.
-   **This standard only changes on request.** New rules come up as the work
    goes on; the user asks explicitly when they want this file changed. Never
    edit it on your own initiative, and never "improve" it while doing another
    task.

Reference documents in `ClaudeStandard/`:
-   `Style/epitech_cpp_coding_style.pdf/.txt`: the official Epitech C++ Coding Style
    (v2.1). Section 8 summarises it with its rule codes.
-   `Style/epitech_c_coding_style.pdf/.txt`: the official Epitech C Coding Style, for
    when C projects come (not covered by this standard yet).

---

## 1. AI usage policy (read first, applies everywhere)

Epitech projects follow a **no AI-written implementation code** rule. This is
the most important rule in this file. It holds even when the user asks to
"fix", "finish" or "make it work": in that case, point out the problem
precisely (file, line, cause) and leave the implementation to the user.

**Exception**: a prompt that starts with `LACKEY` lifts this rule for the
code and settings it asks for (see 2.1).

### 1.1 What Claude may write

-   **Prototypes in header files**: class declarations, method signatures,
    member declarations, `using` aliases, constants, includes the header needs.
-   **File headers**: the Epitech header block of every file, including its
    description line (see 8.1).
-   **Doxygen documentation**: doc comments in headers (see 7.1).
-   **Compile-only stubs**: function bodies that do nothing but let the code
    compile and link. The pattern is:

    ```cpp
    <Class>::<Class>(const <Type> & /*<param>*/)
    {
        // TODO(cambot-a): <what this function must do>
        WARN_FEATURE;
    }
    ```

    and, for a non-void function, a placeholder `return` after the macro:

    ```cpp
    bool <Class>::<isSomething>() const
    {
        // TODO(cambot-a): <what this function must do>
        WARN_FEATURE;
        return false;
    }
    ```

    -   The `// TODO(cambot-a):` comment describes **what must happen**, not
        the architecture or how to do it. The handle is always `cambot-a`, the
        user's GitHub handle (see 2.5).
    -   A stub that bundles several features the user will split later also
        carries `// STUB-FEATURE` (see 2.6), in addition to `WARN_FEATURE;`.
    -   Unused parameters keep their type and have their name commented out
        (`const <Type> & /*<param>*/`, `int /*argc*/`) so the compiler does not
        warn.
    -   The placeholder value is the simplest value of the return type
        (`0`, `false`, `true`, `{}`, `""`, `EPI_FUNC_SUCCESS`, an empty
        container...). It must not try to be "right".
-   **Documentation files** (README, test spec, project `CLAUDE.md`, review
    files): drafted by Claude, then audited and reappropriated by the user.
-   **Empty DFD templates** (see 3.6): the skeleton only, never the contents.

### 1.2 What Claude must never write

-   Real logic in any function body, however small or obvious.
-   The contents of a DFD (nodes, types, deps, transformations, docstrings).
    **No exception.**
-   Design decisions the user has not made. When the docs need a decision that
    was not taken, ask; do not fill the gap silently.

### 1.3 When unsure

If it is not clear whether something counts as implementation (a test body, a
Makefile rule, a config value, a regex...), ask before writing it.

### 1.4 Commits and attribution

When AI drafted part of a commit, the commit carries a co-author trailer (see
10.4). The README's "AI usage" section states the policy publicly:

> Under the project rules, no AI-generated code is used for the
> implementation. AI may draft documentation (READMEs, Doxygen comments),
> which the author then reviews and rewrites.

---

## 2. How the user works with Claude

### 2.1 General attitude

-   The user designs; Claude questions, reviews, documents and scaffolds.
-   Claude runs in **manual mode** (every edit is approved by the user) unless
    the user says otherwise.
-   **`LACKEY`**: when the user wants Claude to write code or change
    settings, their prompt starts with `LACKEY`. It is meant for simple
    chores that take more time than they teach.
    -   It lifts the AI usage policy (1) for what the prompt asks.
    -   "Settings" means any setting or configuration: tool configs, the
        Makefile, VS Code settings, anything at all.
    -   The changes stay as close as possible to the standard and to the
        code already written. Claude does only what was asked, and asks
        when unsure.
    -   Without `LACKEY`, nothing changes: the rules apply as written. When
        the user explicitly lifts a rule, Claude follows that; otherwise
        Claude asks, or does not do it.
-   **`REMIND`**: when the user's prompt starts with `REMIND`, Claude writes
    in the chat a one-line recap of everything done since the last commit,
    to be used as the commit message.
    -   Claude reads the staged changes (`git diff --cached`). If nothing is
        staged, it uses the unstaged changes instead and says so.
    -   The line follows the conventional commit format (10.1), with the
        wording the user's commits already use (lowercase, past tense, e.g.
        `feat: added ...`).
    -   Claude only writes the message: it does not stage, commit or push
        (10.2). It may add one short note when something in the changes
        looks worth checking before committing.
-   **`CLEANUP`**: when the user's prompt starts with `CLEANUP`, Claude runs
    the linters and autofixers on the project, corrects the mistakes the
    autofixers made, and fixes by hand the warnings that are left.
    -   It lifts the AI usage policy (1) for lint and format fixes only. A
        fix that would change behaviour, or that needs a design decision, is
        not applied: Claude lists it in the report and asks.
    -   Before starting, Claude checks `git status`. If there are uncommitted
        changes, it says so and asks whether to go on: the autofixes would
        mix with them in the same diff.
    -   Runs are expensive: `compile_commands.json` is regenerated with a
        full rebuild (5.5). Claude keeps them to a minimum, and uses the
        threaded commands (`run-clang-tidy -j $(nproc)`):
        1.  **One full run**: `make para_fixall` (rebuild, threaded
            clang-tidy fixes, then clang-format).
        2.  **Correct the autofixers' mistakes** in the resulting diff, by
            hand (Edit, never shell scripts). Known mistakes:
            -   preprocessor indentation (G3) lost in headers;
            -   stub methods turned `static`
                (`readability-convert-member-functions-to-static`), and
                `static` placed before `[[nodiscard]]`, which does not
                compile;
            -   a `std::move` doubled by a fix-it;
            -   the Epitech file header (G1) reformatted.
        3.  **Fix the remaining warnings by hand**, from the output of the
            full run.
        4.  **Reruns only on what changed**, without `make` (its lint
            targets trigger the full rebuild again): `run-clang-tidy` with
            the configured flags (`-config-file=.clang-tidy -p=. -j
            $(nproc) -quiet`) and the changed `.cpp` files as arguments,
            `clang-tidy` with the same flags on the changed headers, and
            `clang-format --dry-run` on the changed sources. Claude stops
            rerunning when the changed files are clean.
    -   Claude then reports, in chat: what the autofixers changed, which of
        their mistakes were corrected, what was fixed by hand, and what is
        left (with the reason). It does not stage, commit or push; the
        result is a `style:` commit (6.3) the user makes.
-   **Claude never changes anything it was not asked to change.** Concerns and
    questions are mentioned in chat, or written in a `*_review.md` file that
    Claude may create at any time without asking, then points the user to.
-   Act when you have enough information; ask when you don't. When the user
    says "ask me questions before proceeding", **do not proceed** until the
    questions are answered.
-   Pick the level of detail the case calls for (design level, or technical
    details). The user may ask for a specific approach (details, no details,
    ...), which then applies to that piece of work.
-   Respect "do not look for X" or "X was renamed to Y" instructions. Read the
    current file from disk before reasoning about it: the user often edits,
    renames and moves files between turns. On-disk changes are deliberate;
    never revert them.
-   Use they/them for the user and anyone else whose pronouns are unknown.
-   Point to evidence the user can open: `file:line` as clickable links. When
    the user says they cannot find something you mentioned, give the exact
    location and a likely reason (e.g. gitignored files are excluded from VS
    Code's search by default).
-   When the user asks what you meant by a previous remark, explain the
    concept itself with a concrete example taken from their own document,
    then say how their latest answers resolve it and what is still open.
-   Distinguish **blocking** concerns from **small leftovers** in every
    review.
-   Inside a requested change, list what was inferred rather than stated (a
    derived test case, a wording choice that implies a rule) at the end of the
    report so the user can audit it. Any real decision is asked first, never
    inferred.
-   Never invent rules for the user's style. If a convention is not written
    here or in the project, derive it from the existing files or ask.

### 2.2 The design review cycle (default for every design review)

Unless the user says otherwise, every design review follows this cycle:

1.  **The user lays out a design document** (usually a DFD, see 3), and asks
    for context questions and liabilities.
2.  **Claude reads it and the project specs** (README, test spec, project
    `CLAUDE.md`, existing headers) and answers in chat with:
    -   **Questions**: things Claude needs to know (scope, ownership, rules,
        edge cases). Numbered `Q1`, `Q2`, ...
    -   **Liabilities**: risks in the design. Numbered `L1`, `L2`, ...
    -   **Flags** (optional): factual problems that need no decision, only an
        acknowledgement. Numbered `F1`, `F2`, ...
3.  **The user asks for a file** to answer one by one. Claude writes the review
    file (format in 2.3) next to the document under review, or in the folder
    the work concerns.
4.  **The user answers in the file** and edits the design document. They tag
    each change with an edit marker `[edit n : short description]`, referenced
    from their answers (e.g. "I added X [edit 3 : <short description>]"). They
    may also add a post-scriptum with extra information.
5.  **Claude reads the answers and the updated document**, and answers in chat
    with a **second round**:
    -   say briefly what is now settled;
    -   list what is **still open** (blocking first), each with why it
        matters;
    -   list **smaller leftovers** (inconsistencies, typos, stray text);
    -   check the answers against the specs: an answer that contradicts the
        test spec must be pointed out.
6.  **The user answers the second round in chat.** Claude acknowledges, adds
    short notes only where a decision has a side effect, and says there is
    nothing blocking left when that is the case.
7.  **Propagation**: on request, Claude writes every settled decision into the
    docs: the design document, the README, the test spec and the project
    `CLAUDE.md`. Each file gets the decisions in its own register (rules for
    users in the README, test cases in the test spec, design summary in
    `CLAUDE.md`, node docstrings in the DFD). Then Claude lists, file by
    file, what was added, and lists the inferences separately.
8.  **Scaffolding** (later, on request): headers and stubs from the settled
    design (see 1.1).

### 2.3 Claude's review and question files

Used for design reviews (2.2), for any batch of context questions the user
wants to answer one by one, and for concerns Claude raises on its own (2.1).

-   Every working file Claude creates for the user ends in `_review.md`
    (`<document>_review.md`, `<topic>_questions_review.md`...): `*_review.md`
    is in `.gitignore`, so these working files are never committed.
-   Markdown, starts with the Epitech header as an HTML comment (see 8.1).
-   Layout:

    ```markdown
    <!--
    -- EPITECH PROJECT, <current_year>
    -- <file_name>_review.md
    -- File description:
    -- <one line purpose>
    -->

    # <title>

    Write your answer under each `> answer:` line.

    ## Questions

    ### Q1. <short question title>
    <the question in a few lines, 80 columns max>

    > answer:

    ## Liabilities

    ### L1. <short liability title>
    <the risk and why it matters>

    > answer:

    ## Flags (no answer needed, just acknowledge or correct)

    ### F1. <short title>
    <the fact>

    > answer:

    ## Anything else

    ### Q<n>. Anything I didn't ask
    Any habit, preference or rule you want that didn't come up?

    > answer:
    ```
-   Questions are grouped under thematic `##` sections when there are many.
-   Always end with an open "Anything I didn't ask" question.
-   Lines wrapped at 80 columns.
-   The user's answers may be partial: report the unanswered ones and apply a
    sensible default only for things with an obvious default, saying so.

### 2.4 The user's own review files

The user audits everything Claude writes (code, docs, this file) and answers
with their own `*_review.md` file. These are meant to be understood, not
standardised: free-form, usually a quoted excerpt with its line numbers, a
comment, and an `> answer:` line for Claude (later rounds use `> re answer:`).

-   A comment can be a correction, context to add to the standard, or a
    question for Claude.
-   Claude reads the whole file, answers each comment under its
    `> answer:` line, and **may challenge** any comment (give the reason and a
    proposal).
-   **Answering is answer-only**: Claude does not edit the code or the docs
    until the user says to apply the changes. Then Claude applies everything
    agreed in the file in one pass and lists what changed.
-   Claude keeps the user's text exactly as written when it fills in answers.

### 2.5 The user's names

`Arcamb`, `mint`, `uzerot` (also `uzerot-ii`), `nor_ant` and `cambot-a` are
all the user. `cambot-a` is the user's GitHub handle, and the one to use in
project files (e.g. `// TODO(cambot-a):`).
**Notify the user whenever `uzerot` or `nor_ant` appears in a project file**:
teammates would not recognise them.

### 2.6 `STUB-FEATURE`

`STUB-FEATURE` means: "the user has seen that this bundles several features
and will split it when developing it". It can appear in any comment: a stub's
body, a DFD docstring, a Doxygen comment, any documentation.

-   Claude does **not** flag code or documentation marked `STUB-FEATURE` as
    doing too much or as missing its sub-features.
-   Unmarked stubs or documentation that concentrate many features may be
    flagged (D1, single responsibility).
-   In a stub it comes in addition to `WARN_FEATURE;`, never instead of it:

    ```cpp
    <Class>::<Class>(const std::string &fileName)
    {
        // TODO(cambot-a): check the arguments, open the file, check the
        // syntax, tokenize and convert
        // STUB-FEATURE
        WARN_FEATURE;
    }
    ```
-   Like `WARN_FEATURE`, it must not appear in production code.

### 2.7 Examples of problems found in past reviews

Every review looks for **any** problem: each review has its own problems and
each problem its own approach. The examples below are not a checklist and not
an order; they only show the kind of things that came up.

-   **Scope**: flagging something the document declares out of scope or marks
    `STUB-FEATURE`. Don't.
-   **Data vs control flow**: a DFD shows how data is produced, not who drives
    the program over time; ask who calls what, in which order, and what
    triggers each transition.
-   **Responsibilities**: a class mixing fixed configuration, mutable progress
    and logic is hard to unit test and to reuse (unless marked
    `STUB-FEATURE`).
-   **Time, I/O and concurrency**: data from the network, the user or other
    threads/processes arrives piece by piece and at unpredictable times. Check
    who waits, who accumulates the pieces and decides they are complete, what
    happens on disconnects or failures, and which state is shared between
    threads/processes.
-   **Formulas**: units, ranges, what a variable is measured from, whether it
    scales with the parameters it should, rounding into the target type, sign
    issues with unsigned types.
-   **Edge rules**: early, late, repeated, invalid or missing inputs; ties;
    letter case; empty collections.
-   **Testability**: functional tests compare exact output, so randomness must
    be deterministic; test modes must work without the network and without
    real waiting.
-   **Spec conformity**: an answer or a design that contradicts the test spec
    or the README.
-   **Consistency**: the same type spelled or typed differently in two places,
    `deps` not matching `trans` arguments, mismatched closing tags, stray text,
    outdated titles after renames.
-   **Destructors**: a destructor doing I/O cannot report failures by
    throwing.
-   **Missing layers**: e.g. nothing converting raw bytes into structured
    data. If the user says "later", note it and move on.

---

## 3. Data Flow Diagrams (DFDs)

### 3.1 What a DFD is

A DFD (Data Flow Diagram) describes how data is transformed, as a mermaid
flowchart. It covers one of two scopes, chosen by the user:
-   **a class construction**: what happens to the data inside a complex
    constructor: which inputs it starts from, which intermediary values are
    derived, which fields it ends up with, and how those fields are then used;
-   **a program**: how the program's data is transformed through its
    execution, from its arguments to its output.

It only shows data transformations. It is a broad clarification: data that is
out of the scope of the main transformation (sub-features, internal workings
of a sub-component) is left out, and sub-components are assumed to work as
described. A complex sub-construction can get its own DFD later. Fields that
obviously exist and are not reused later may be left implied.

The user writes DFDs. Claude reviews them and may offer an empty template
(3.6), **never the contents**.

### 3.2 Location and naming

-   `docs/DFDs/<name>DFD.mermaid`, where `<name>` is the class or the program
    the DFD describes (`fractalDFD.mermaid`).
-   A mermaid file: the header, the title and the legend are `%%` comments at
    the top, then the diagram.
-   They live in `docs/` so they are committed and stay out of the root.
-   "DFD" is the existing concept the files refer to; do not make up another
    name.

### 3.3 Header and legend

```
%%
%% EPITECH PROJECT, <current_year>
%% <name>DFD.mermaid
%% File description:
%% describes how <Name> transforms its data using the DFD format
%% (Data Flow Diagram) with mermaid
%%

%% # <Name> Data Flow Diagram (DFD) :
%%
%% ## Legend
%% The goal of this document is to lay out a program's (or a class's) variable
%% construction as extensively as possible by representing how data is
%% transformed in the code.
%% Since this is only broad clarification, some data/processes are irrelevant to
%% it, usually things that are being left out are items out of the scope of the
%% main data transform, like sub features.
%% This document is read as an ordered list of Nodes that each represent a
%% variable and its origins in a vertical graph fashion.

flowchart TD

ORIGIN{"ORIGIN"}
...
```

For a class construction, the description line says
`describes how <Name>::<Name>() creates its fields ...` instead.

This description is only a template for the DFDs Claude writes (templates,
3.6); the user words their own description as they want.

### 3.4 Graph format

The diagram is a `flowchart TD` (top-down). It starts from an
`ORIGIN{"ORIGIN"}` node linked to the first transformations.

Every label is quoted, `["..."]` and `{"..."}`: mermaid rejects characters
such as `(` in an unquoted label.

Shapes:
-   **Variable** (a node): a rectangle labelled `["<Type> : <name>"]`:

    ```
    args["ProgramArgs : args"]
    ```
-   **Object whose members matter**: a `subgraph` with the same label, its
    members as variables inside it. A member's id is `<object>_<member>`, so
    members of two objects never share a mermaid node, and its label is
    `["<Type> : <member>"]`. In comments and calls, a member is written
    `<object>.<member>` (`%% deps: config.width`):

    ```
    subgraph config["Config : config"]
      config_width["std::size_t : width"]
      config_height["std::size_t : height"]
    end %% /config
    ```
-   **Initial value**: a variable or member with a fixed initial value shows
    it in its label: `["<Type> : <name> = <value>"]`
    (`["std::vector<double> : topLeft = -2, -2"]`).
-   **Transformation**: a diamond holding the single call that produces the
    variable, **with its arguments written out**:
    `<id>{"<Class>(depA, depB)"}`, `<id>{"depA.getSomething()"}`. Every dep
    has an arrow into the diamond, and the diamond has an arrow to the
    variable it produces.
-   **Transformation ids**: `<Class>_ctor` for a constructor
    (`ThreadPool_ctor`), `<Class>_<method>` for a method
    (`ScreenPortion_translate`). A constructor that does something specific
    gets a suffix naming what it does (`ScreenPortion_ctor_init`, which
    creates a base for the class).

Each variable is written as a block: the shape, its metadata as `%%`
comments, the edges of its transformation, and a closing comment that repeats
the shape line exactly:

```
<name>["<Type> : <name>"]
  %% deps:
  %%  depA
  %%  depB
  %% trans:
  depA --> <id>
  depB --> <id>
  <id>{"<Class>(depA, depB)"}
  <id> --> <name>
  %% brief: <a brief description>
  %% docstring: <docstring>
%% /<name>["<Type> : <name>"]
```

-   All four fields are kept. `trans:` introduces the edges listed right under
    it, which are the transformation.
-   Edges: one line per dep into the diamond (arrows may be aligned with
    spaces), then the diamond declared alone, then the edge to the variable.
    When the whole declaration is short enough, a one-liner is also
    accepted: `args --> FractalArgs_ctor{"FractalArgs(args)"} --> fractalArgs`.
-   `deps` is either on one line (`%% deps: depA, depB`), or one per line
    under an empty `%% deps:`, each indented with two spaces after the `%%`
    and with no commas.
-   Every field may continue on the next `%%` lines (long `deps`, multi-line
    docstrings, lists); node connections may be split over several lines.
-   80 columns is a soft limit in DFDs: a label may go past it.
-   `/` means "none" (e.g. `%% deps: /` for a starting node).
-   One node = one variable. The node name is the variable name (camelCase);
    constants use UPPER_CASE names.
-   The closing comment repeats the shape line exactly
    (`%% /<name>["<Type> : <name>"]`): it keeps the file consistent and lets
    nodes be found or parsed reliably (search, scripts).
-   `<Type>` is the real C++ type (`std::size_t`, `std::string`,
    `std::vector<std::string>`, class names).
-   `deps` only lists other nodes, and they are exactly the arguments of the
    call in the transformation. Use `.` on objects, not `->`.
-   `docstring` of a class-typed node may list what the class contains: its
    members, methods with signatures and a short description, nested helper
    classes, rules that apply to it, `TBD` for signatures not decided yet,
    `STUB-FEATURE` where it bundles features to split later.
-   Constant nodes may exist when they make sense for the diagram; they are
    not mandatory.

### 3.5 Sections

Sections are `subgraph` blocks, opened and closed with a banner comment
padded with `%` to exactly 80 columns:

```
subgraph <section> %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% <section>
...
end %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /<section>
```

All sections are optional. Section names are snake_case (`cli_parse`,
`thread_pool`); a class name inside one keeps its case
(`ScreenPortion_construction`).
A typical class construction DFD uses, in this order:

1.  the starting nodes: the raw inputs;
2.  the preliminary transformations: the inputs and the first objects built
    from them;
3.  the intermediary transformations: every node between the preliminary
    objects and the target fields, including the target fields themselves;
4.  the usage of the target fields after construction (e.g. in the method
    that uses them, if there is one).

A program DFD follows the stages of the program instead (e.g. argument
parsing, generation, output).

The user may also keep a changelog of `[edit n : ...]` markers as `%%`
comments at the top of the file, above the diagram, while a review is in
progress, and remove it once the review is done.

### 3.6 Empty template Claude may offer

Only the skeleton: header, title, legend, `flowchart TD` and
`ORIGIN{"ORIGIN"}`, the section subgraphs, and in each section an empty node
block such as:

```
<name>["<Type> : <name>"]
  %% deps:
  %% trans:
  %% brief:
  %% docstring:
%% /<name>["<Type> : <name>"]
```

No real node names, types, dependencies, transformations or descriptions.

---

## 4. Project file tree

```
.
├── CLAUDE.md               project instructions (gitignored with /CLAUDE.md)
├── ClaudeStandard/         this standard and the Epitech style PDFs
│   ├── CLAUDE.md
│   └── Style
│       ├── epitech_cpp_coding_style.pdf
│       └── epitech_c_coding_style.pdf
├── Makefile
├── README.md
├── LICENSE                 MIT, always
├── Doxyfile                standard Doxygen configuration (see 7.1)
├── .clang-format           formatting rules (see 6)
├── .clang-tidy             lint rules (see 6)
├── .gitignore
├── TODO.md                 the user's personal task list (gitignored)
├── test_prerequisites_list.md   TDD/CI spec (see 9.3)
├── config/                 example input/config files of the project
├── docs/
│   ├── DFDs/               Data Flow Diagrams (see 3)
│   ├── style/              Doxygen theme: main.css, new_header.html,
│   │                       new_footer.html
│   └── html/               generated by `make docs` (gitignored)
├── include/                all headers
│   ├── StdEpitech.hpp      shared return codes and WARN_FEATURE (see 8.4)
│   ├── Exceptions/         one exception class per file (see 8.5)
│   └── <Module>/           headers of a module / program
├── src/
│   ├── *.cpp               code shared by every program (top level only)
│   └── <Program>/          one folder per program, with its main.cpp
│       └── **/*.cpp        found recursively
├── libs/                   the user's personal static and dynamic libraries,
│                           one lib<name>/ each
├── tests/                  Criterion unit tests
└── tmp/                    local experiments, gitignored, never committed
```

Rules:
-   Every folder name is PascalCase (N2): `src/<Program>`,
    `include/Exceptions`... Conventional root folders (`src`, `include`,
    `libs`, `tests`, `docs`, `config`, `tmp`) stay lowercase.
-   Headers are included through `-iquote ./include`, always with their
    folder: `"<Module>/<Class>.hpp"`, `"Exceptions/<Name>Exception.hpp"`,
    `"StdEpitech.hpp"`.
-   New `.cpp` files under `src/<Program>/` need no Makefile edit.
-   Single-program projects keep the same tree with one `src/<Program>/`
    folder (or the sources directly under `src/` with subfolders), and the
    Makefile has a single main (see 5.6).
-   Markdown documents that must be committed do not stay at the root unless
    they are standard root files (README, test spec): move them under `docs/`.

---

## 5. Makefile

The Makefile is a template reused across projects. Its layout and comment
style are part of the standard.

### 5.1 Placeholders used in this section

-   `<Program>`: the name of a program's source folder, in PascalCase
    (`src/<Program>/`), e.g. `src/Program1/`.
-   `<PROGRAM>`: the same name in UPPER_CASE, used as a variable prefix, e.g.
    `PROGRAM1`, is any name given to a program, giving `PROGRAM1_SRC_DIR`, `PROGRAM1_SRC`, `PROGRAM1_OBJ`, `PROGRAM1_BIN`.
-   `<GROUP>`: either `SHARED` (the shared sources) or one `<PROGRAM>`, e.g.
    `SHARED_OBJ`, `PROGRAM1_OBJ`.
-   `<binary>`: the name of the executable a program produces.

Example with two programs: `src/Program1/` and `src/Program2/` give the
variables `PROGRAM1_SRC_DIR`, `PROGRAM1_SRC`, `PROGRAM1_OBJ`, `PROGRAM1_BIN`
and `PROGRAM2_SRC_DIR`, `PROGRAM2_SRC`, `PROGRAM2_OBJ`, `PROGRAM2_BIN`, next
to `SHARED_SRC` and `SHARED_OBJ` for `src/*.cpp`.

### 5.2 Layout

-   Epitech header with `##` comments.
-   Two top-level banners:
    `## ~~~~~~~~~~ VARIABLES ~~~~~~~~~~` and `## ~~~~~~~~~~ RECIPES ~~~~~~~~~~`
    (tildes pad the line to 80 columns, title centred).
-   Sub-sections inside each banner:
    `#             ~~~~~~~~~~~~~~~~~~~~ <name> ~~~~~~~~~~~~~~~~~~~            `
    (indented, centred, same total width).
-   Small comments on their own line start with `#\t`.
-   Variables are aligned with tabs: `NAME\t=\tvalue`.

### 5.3 Variables

-   **Sources**, one block for the shared code and one per program:
    -   `SRC_DIR = src`
    -   `SHARED_SRC = $(sort $(shell find $(SRC_DIR) -maxdepth 1 -type f -name '*.cpp'))`
        (top level only; potentially aggregated into libs later)
    -   `<PROGRAM>_SRC_DIR = $(SRC_DIR)/<Program>`
    -   `<PROGRAM>_SRC := $(sort $(shell find $(<PROGRAM>_SRC_DIR) -type f -name '*.cpp'))`
        (recursive)
    -   `<GROUP>_OBJ = $(<GROUP>_SRC:%.cpp=%.o)` for the shared group and for
        each program
    -   `SRC`, `OBJ`: the global lists
    -   `HEADERS = $(sort $(shell find ./include -type f -name '*.hpp'))`
    -   `PROJECT_FILES = $(SRC) $(HEADERS)`: only used by the clang-tidy rules
-   **Conventional**: `SHELL = /bin/sh`, `MAKE = make`.
-   **Linker**: `LDFLAGS = -L./`, `LDLIBS = # -l...`.
-   **Compiler**: `CXX = g++`,
    `CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -O0`,
    `CPPFLAGS = -iquote./include` (each with a comment saying what the
    acronym stands for).
    **No optimisation, in every build** (`-O0` in `CXXFLAGS`, so release and
    debug alike): optimisations can break code silently. Never suggest
    `-O2`/`-O3`.
-   **Binary names**: one `<PROGRAM>_BIN = <binary>` per program.
-   **Libs**: `LIBS = # libfoo.a ...`.
-   **Linters**: `CLANG_TIDY = clang-tidy`, `CLANG_FORMAT = clang-format`.
-   **Debug / tests**:
    -   `DEBUG_OBJ_DIR = debugObjs`
    -   `DEBUG_CPPFLAGS += -DDEBUG`
    -   `DEBUG_CXXFLAGS += -g3 --coverage`
    -   `DEBUG_LDLIBS = -lcriterion`
    -   `GCOVR_OUT = .coverage.txt`
    -   `DEBUG_<GROUP>_OBJ = $(addprefix $(DEBUG_OBJ_DIR)/, $(<GROUP>_OBJ))`
    -   `TEST_SRC = $(sort $(shell find ./tests -type f -name '*.cpp'))`
    -   `TESTS_BIN = crit_tests`

File lists are always `$(sort ...)` so builds are reproducible.

### 5.4 Rules

| Rule | What it does |
|---|---|
| `all` | builds every binary, always in release mode (no `-DDEBUG`, no debug info; debug builds go through `debug`) |
| `re` | `fclean all` |
| `<binary>` | links the shared objects and the program's objects |
| `<binary>.debug` | same with debug objects and debug flags |
| `debug` | every `.debug` binary |
| `$(DEBUG_OBJ_DIR)/%.o` | compiles a `.cpp` into `debugObjs/<same path>.o` with `-DDEBUG -g3 --coverage` (target-specific variables, `mkdir -p $(@D)`) |
| `$(TESTS_BIN)` (`crit_tests`) | links the debug objects **minus every `main.o`** (`filter-out`) with `tests/*.cpp` and `-lcriterion` |
| `$(GCOVR_OUT)` | runs `crit_tests`, then `gcovr --txt .coverage.txt` |
| `tests_run` | builds and runs the tests, prints the coverage |
| `compile_commands.json` | `fclean`, then `bear -- make re` |
| `tidylint` / `tidyfix` | `clang-tidy` (`-fix`) on `PROJECT_FILES` (sources and headers) |
| `formatlint` / `formatfix` | `clang-format --dry-run` / `-i` on `SRC` only |
| `lintall` | `tidylint formatlint` |
| `fixall` | `tidyfix formatlint formatfix` |
| `libs`, `lib%.a` | `make -C libs/lib$*` for each lib of `LIBS` |
| `docs` | `doxygen ./Doxyfile` |
| `docs_fclean` / `docs_re` | remove `docs/html` / rebuild the docs |
| `mostlyclean` | removes objects, `.coverage.txt`, `debugObjs/` |
| `clean` | `mostlyclean` |
| `fclean` | `clean docs_fclean`, then binaries, `.debug` binaries, `compile_commands.json`, `crit_tests`, its `.gcda`/`.gcno` |

Then `.PHONY:` with every non-file rule and `.NOTPARALLEL: re lintall fixall`.

### 5.5 Notes

-   Release objects sit next to their sources (`src/X.o`); debug objects are
    isolated in `debugObjs/` so a debug or test build never mixes with a
    release build.
-   Lint targets regenerate `compile_commands.json` with `bear`, so they do a
    full clean rebuild each time.
-   `formatlint` has no `--Werror`: formatting differences are reported but do
    not fail `lintall`.
-   `clang-format` only runs on sources, not headers: because it does not apply the
    Epitech indentation of preprocessor directives properly in headers.
-   The link line is
    `$(CXX) $(LDFLAGS) $(CPPFLAGS) $(CXXFLAGS) -o <binary> <objects> $(LDLIBS)`.
-   Libraries go in `libs/lib<name>/` with their own Makefile; add
    `lib<name>.a` to `LIBS` and `-l<name>` to `LDLIBS`. Only static libraries
    (`lib%.a`) have a rule for now; dynamic libraries would need a `lib%.so`
    rule and a way for the binaries to find them at run time.
-   Generated files, all gitignored: binaries, `<binary>.debug`, `crit_tests`,
    `*.o`, `debugObjs/`, `*.gcda`, `*.gcno`, `.coverage.txt`,
    `compile_commands.json`, `docs/html/`.

### 5.6 Single-program projects

Same Makefile with one source block: `SHARED_SRC` may disappear and the
program's sources are found recursively; there is a single `main.o` to filter
out of the test binary.

---

## 6. Lint and format configuration

Both files start with the Epitech header in `##` comments and the description
"Arcamb's default .clang-format/.clang-tidy config file! !^o.o^!".

### 6.1 `.clang-format`

-   `Language: Cpp`, `BasedOnStyle: Google`, `Standard: Latest`.
-   Indentation: `IndentWidth: 4`, `AccessModifierOffset: -4` (`public:`
    aligned with `class`), `ColumnLimit: 80`, `IndentPPDirectives: Leave`,
    `PPIndentWidth: 4`.
-   Braces: `BreakBeforeBraces: Custom` with `AfterFunction: true`,
    `AfterClass/Struct/Namespace: false`, `AfterControlStatement: Never`,
    `BeforeElse: false`, `SplitEmptyFunction: false`; `InsertBraces: true`.
-   One-liners: `AllowShortIfStatementsOnASingleLine: Never`,
    `AllowShortLoopsOnASingleLine: false`,
    `AllowShortFunctionsOnASingleLine: Inline`.
-   Pointers: `PointerAlignment: Right`, `DerivePointerAlignment: false`.
-   Includes: `SortIncludes: CaseSensitive`, `IncludeBlocks: Regroup`.
-   Sections separated by `# ~~~~~ name ~~~~~` comments; each option may carry
    a short trailing comment showing its effect.

### 6.2 `.clang-tidy`

-   `HeaderFileExtensions: ['hpp']`, `ImplementationFileExtensions: ['cpp']`,
    `FormatStyle: file`, `InheritParentConfig: false`,
    `HeaderFilterRegex: '.*'`.
-   Naming (`readability-identifier-naming`): classes `CamelCase`, functions
    and variables `camelBack`, private members suffixed `_`, constants
    `UPPER_CASE`, local constants `camelBack`.
-   Checks: `-*`, then `bugprone-*`, `clang-diagnostic-*`, `misc-*`,
    `modernize-*` (minus `modernize-use-trailing-return-type`),
    `performance-*`, `portability-*`, `readability-*`, `clang-analyzer-*`,
    `cert-*`, `cppcoreguidelines-*`, `google-*`.
-   Kept commented out for later: `fuchsia-*` (too strict), `abseil-*`,
    `altera-*`, `concurrency-*`, `boost-*`,
    `-bugprone-easily-swappable-parameters`.
-   When a check must be silenced on purpose, use a scoped
    `// NOLINTBEGIN(check-name)` / `// NOLINTEND(check-name)` pair around the
    smallest possible block, never a blanket `NOLINT`.

### 6.3 Workflow

`make lintall` must pass before a commit. `make fixall` applies fixes; the
result is committed as a `style:` commit ("ran make fixall"). The `CLEANUP`
command (2.1) has Claude run the whole cycle, threaded.

---

## 7. Documentation

### 7.1 Doxygen

-   The `Doxyfile` is a standard configuration (from Perle Pigache) used in
    every project, with its theme in `docs/style/` (`main.css`,
    `new_header.html`, `new_footer.html`). `OUTPUT_DIRECTORY = docs/`.
    Per project, only the project fields change (`PROJECT_NAME`,
    `PROJECT_NUMBER`, `PROJECT_BRIEF`, inputs).
-   `make docs` builds it, `make docs_fclean` removes `docs/html`.
-   Doc comments go in headers, in Javadoc style:

    ```cpp
    /**
     * @class <Class>
     *
     * @brief <one line summary>
     *
     * <detailed description>
     *
     * @note <caveat, e.g. a system call that may fail>
     *
     * @see <OtherClass>, <short explanation>
     */
    ```

    Methods use `@brief`, a detailed description, `@param`, `@returns`,
    `@throws`, `@note`, `@see name, short explanation`. Macros use `\def`.
-   A function that uses `std::endl` on purpose says so in its Doxygen comment
    (flush before a potential crash), see 8.3.
-   Full Doxygen is postponed until the code is stable; until then, keep doc
    comments short and do not flag missing ones in audits.

### 7.2 README

Based on the [README-Template.md](https://gist.github.com/DomPizzie/7a5ff55ffa9081f2de27c315f5018afc)
gist. Sections:

1.  `# <Project>` and one-line description.
2.  `## Description`: the binaries with their usage line, then how the
    program behaves, step by step, then the rules.
3.  `## Getting Started`: `### Dependencies`, `### Installing`,
    `### Building` (make rules), `### Running` (usage and arguments; "On
    error, the program exits with code `84`.").
4.  Project-specific sections (e.g. input file format and validation rules).
5.  `## Development`: `### Project layout` (tree), `### Linting`, `### Tests`
    (TDD, Criterion, functional tests, link to the test spec),
    `### Coding style` (summary), `### Roadmap` (milestones table),
    `### AI usage` (see 1.4).
6.  `## Help`, `## Authors` (name, GitHub, LinkedIn), `## Version History`,
    `## License` (MIT), `## Acknowledgments` (the template link).

Plain, factual English. Behaviour rules written for users of the program.

### 7.3 License

Every project is under the MIT License: `LICENSE` at the root, and a
`## License` section in the README pointing to it.

### 7.4 Project `CLAUDE.md`

At the root, gitignored (`/CLAUDE.md` in `.gitignore`, rooted so that
`ClaudeStandard/CLAUDE.md` stays versioned). Built from this standard (see the
top of this file). Contains: the import line of this standard, the project's
purpose and binaries, its architecture constraints, its current state, its
commands, its build layout, its design (classes, rules) with links to the DFDs
and review files, its input formats, a pointer to the test spec, and an
explicit list of project exceptions to this standard, if any.

---

## 8. Coding style (Epitech C++ Coding Style v2.1)

The official rules are in `ClaudeStandard/epitech_cpp_coding_style.pdf`. They
are summarised below with their codes (8.2); the user's house practices, which
come on top of them, are listed separately (8.3). `.clang-format` and
`.clang-tidy` check part of both; the rest is checked by hand.

General points from the PDF:
-   Three severity levels: major, minor, info. Rules not written in the PDF
    ("implicit rules") count as info.
-   A rule may be broken with a complete, relevant, long-term justification;
    the proofreader decides whether it holds. This extremely rare and should be
    avoided unless it is not possible to do otherwise.
-   When flagging a violation, cite the rule code (e.g. "F5", "S2").

### 8.1 File headers (G1)

Every file starts with the Epitech header.

**The year is critical.** It must be the current year, the year the project is
done. Educators can take down an entire project on suspicion of copy-paste
because of a wrong year in a header. The user generates headers with a VS
Code snippet that fills in the right year automatically.
-   Every header Claude writes uses the current year (check today's date, do
    not copy the year from another file blindly).
-   Whenever Claude reads a file whose header year is wrong (an old year, a
    future year, a missing year), **notify the user immediately**, with the
    file path, even when the task is about something else.

The header is exactly the following (this is what evaluations expect, even
though the PDF's G1 example shows the project name on the second line):

```cpp
/*
** EPITECH PROJECT, <current_year>
** <file_name_with_extension>
** File description:
** <file_description>
*/
```

`<file_description>` is a short lowercase phrase, following this pattern:
-   `.hpp`: `declaration of <Class>, <its role in one phrase>`
-   `.cpp`: `implementation of <Class>`
-   `main.cpp`: `entry point of <binary>`
-   Markdown and other files: `<what the document is for>`

The other file types use the same five lines with their own comment syntax.

Makefile and YAML-like configs (`.clang-format`, `.clang-tidy`):

```make
##
## EPITECH PROJECT, <current_year>
## <file_name_with_extension>
## File description:
## <file_description>
##
```

Markdown:

```markdown
<!--
-- EPITECH PROJECT, <current_year>
-- <file_name_with_extension>
-- File description:
-- <file_description>
-->
```

(Older spec files may use the same header in a fenced code block instead;
keep what a file already uses.)

### 8.2 Official rules, by code

**D - Design**
-   **D1** Single responsibility: classes and functions do one thing and do
    not mix levels of abstraction (see `STUB-FEATURE`, 2.6).
-   **D2** Open/closed: only the member functions that must be exposed are
    public; all attributes private, accessed through getters/setters.
-   **D3** Liskov substitution: subtypes keep their parents' behaviour.
-   **D4** Dependency inversion: use interfaces and abstract classes as often
    as possible.
-   **D5** Constness: every member function that does not modify the instance
    is `const`.
-   **D6** RAII: a class releases its resources in its destructor; an object
    is ready for use right after construction (no `init`/`open` call).

**N - Naming**
-   **N1** Meaningful names in correct English; abbreviations only when they
    shorten a lot without losing meaning.
-   **N2** A file is named after the class it defines; files and folders in
    PascalCase.
-   **N3** Functions: camelCase, contain a verb, say what they do.
-   **N4** Variables: camelCase, a noun, no verb. Macros, global constants and
    enum values: UPPER_CASE with underscores.
-   **N5** Types: PascalCase, a singular noun, no verb.

**O - File organisation**
-   **O1** The turn-in directory contains only files needed for compilation
    (no compiled, temporary or unnecessary files).
-   **O2** Extensions `.cpp`, `.hpp`, `.tpp` only.
-   **O3** A source file matches a class and groups all its functions.

**G - Global scope**
-   **G1** The Epitech header on every source file, Makefile, CMakeLists
    (see 8.1).
-   **G2** Exactly one empty line between function implementations.
-   **G3** Preprocessor directives indented by level of nesting (4 spaces,
    L2):

    ```cpp
    #ifndef <FILENAME>_HPP_
        #define <FILENAME>_HPP_
        #include <stdexcept>

    class <Name>Exception : public std::runtime_error {
    public:
        using std::runtime_error::runtime_error;
    };

    #endif /* <FILENAME>_HPP_ */
    ```
-   **G4** Avoid global variables and singletons.
-   **G5** Globals and functions not used outside their compilation unit are
    `static`.
-   **G6** Non-trivial constants are constant (preferably `constexpr`) globals;
    functions that can be evaluated at compile time are `consteval`.
-   **G7** Template parameters on their own line, before the class or
    function name.
-   **G8** No plain C functions apart from `main`: all code is in a class.

**F - Functions**
-   **F1** As short as possible; more than 20 lines probably means too many
    tasks.
-   **F2** At most 80 columns per line inside functions.
-   **F3** At most 5 parameters (no variadics to get around it).
-   **F4** No `void` parameter list: `int f();`.
-   **F5** No comments inside function bodies; a header comment explains the
    function.
-   **F6** `virtual` only when necessary; `override` and `final` whenever
    relevant.
-   **F7** Callables passed as `std::function` or pointer to member function,
    never a function pointer.
-   **F8** Structures and objects passed by reference, not by pointer or copy,
    unless a copy is needed.

**L - Layout inside a function**
-   **L1** One statement per line: no chained assignments, no several
    statements on one line, no assignment inside a condition, no
    `if (cond) return x;` on one line.
-   **L2** 4-space indentation, no tabs; each new scope adds a level.
-   **L3** A space after commas and keywords with arguments (`return 1;`, not
    `return (1);`); none between a function name and `(`, none after a unary
    operator (`sizeof` is one); spaces around binary and ternary operators.
-   **L4** Opening brace at the end of the line, except for functions (alone
    on the next line); closing brace alone on its line, except before `else`.
-   **L5** Variables declared when needed, initialised at declaration, one per
    line.
-   **L6** Line breaks where they help comprehension.

**V - Variables and types**
-   **V1** `*` and `&` attached to the name: `int *a`,
    `const std::string &str`.
-   **V2** Structs only for PODs with no internal logic; anything with
    behaviour is a class.

**C - Control structures**
-   **C1** At most 3 branches per `if` chain, excluding error handling
    (otherwise an `std::unordered_map` of `std::function`); avoid nesting of
    depth 3 or more.
-   **C2** Simple ternaries only: never nested or chained, never to control
    the program flow.
-   **C3** No `goto`.
-   **C4** `for` condition and iteration expressions hold one instruction each.
-   **C5** Prefer range-based `for`.

**A - Advanced**
-   **A1** Pointers and references are `const` when the object is not
    modified.
-   **A2** The most precise scalar type (`unsigned`, `std::size_t`...).
-   **A3** Never `NULL`, always `nullptr`; avoid null pointers.
-   **A4** `auto` as often as possible without harming clarity.
-   **A5** The most precise C++ cast; C-style casts only between scalars.
-   **A6** Avoid the C standard library; use its C++ counterparts.
-   **A7** Every call to a C library function is encapsulated.
-   **A8** `if constexpr` instead of `std::enable_if` (C++17 and later).
-   **A9** No `using namespace`.

**H - Header files**
-   **H1** Headers only hold prototypes, type/class/struct/enum declarations,
    global variable declarations, macros, templates and trivial
    getters/setters. A header includes another header only if it needs it
    itself.
-   **H2** `#ifndef`/`#define`/`#endif` guards; `#pragma once` forbidden.
-   **H3** No macro instead of a constant; a macro matches a single statement.

**K - Classes**
-   **K1** Consistent attribute naming (an underscore is allowed).
-   **K2** Members initialised in the constructor list, not in the body.
-   **K3** Access modifiers aligned with `class`; `public` first, then
    `protected`, then `private`.
-   **K4** No `friend`, unless it makes the code much simpler without breaking
    encapsulation.
-   **K5** Operators overloaded only with their original meaning
    (`operator<<` on a `std::ostream` serialises).
-   **K6** Type aliases with `using`, never `typedef`.

**S - STL**
-   **S1** The most accurate STL container for the use.
-   **S2** Heap objects always managed by a smart pointer, an
    `std::unique_ptr` rather than an `std::shared_ptr`; never call `delete`.
    This rule is often forgotten about and it is not blocking in a project.
    It is worth Mentionning when it's broken but it might not be fixed.
-   **S3** Standard algorithms as often as possible (with lambdas).

**E - Error handling**
-   **E1** Never call `exit`, `abort`, `std::terminate` or similar.
-   **E2** The return type matches what the function's name implies.
-   **E3** An error that the return value cannot convey is thrown as an
    exception.
-   **E4** The exception type reflects the nature of the error.
-   **E5** Functions not expected to throw are `noexcept`.
-   **E6** A single expected exit point (one `return`); error cases excepted.

### 8.3 House practices (on top of the official rules)

-   The file header description follows the pattern in 8.1.
-   Private members suffixed `_` (K1 consistency, enforced by clang-tidy's
    naming options).
-   Single-argument constructors `explicit` (enforced by clang-tidy's
    `google-explicit-constructor`).
-   Braces always inserted, even for single-line scopes (`InsertBraces`), and
    no short functions on one line outside class bodies.
-   Every header a file uses is included explicitly, even when another header
    already brings it in (deliberate, do not flag).
-   `std::endl` is flagged (clang-tidy's `performance-avoid-endl` does too),
    unless the function's Doxygen comment clearly states that it flushes
    before a potential crash. Otherwise use `'\n'`.
-   `// TODO(cambot-a):` + `WARN_FEATURE;` (+ `// STUB-FEATURE`) in stubs: a
    temporary exception to F5, removed before production.
-   Tests follow the same style as the sources (`nullptr`...).

### 8.4 `include/StdEpitech.hpp`

Shared by every program:

```cpp
inline constexpr int EPI_EXIT_FAILURE = 84;
inline constexpr int EPI_EXIT_SUCCESS = 0;
inline constexpr int EPI_FUNC_FAILURE = -1;
inline constexpr int EPI_FUNC_SUCCESS = 0;
```

-   Programs exit with `EPI_EXIT_FAILURE` (84) on error and
    `EPI_EXIT_SUCCESS` otherwise; functions returning a status use
    `EPI_FUNC_*`.
-   `WARN_FEATURE` marks unimplemented code paths. Built with `-DDEBUG` (debug
    and test builds), it prints `file:line:column: warning: '<function>'
    is unfinished code` to `std::cerr` with `std::endl`, using
    `std::source_location`. In release builds it expands to nothing. Its
    includes and the `std::endl` are wrapped in scoped `NOLINT` blocks. It is
    removed from all the code before production.

### 8.5 Errors in practice

-   Each exception is a `std::runtime_error` subclass in
    `include/Exceptions/<Name>Exception.hpp` that only inherits the
    constructors (`using std::runtime_error::runtime_error;`) (E3, E4).
-   `main` catches them, **one `catch` per exception type** (deliberate:
    explicit errors during development), prints `e.what()` to `std::cerr`
    and returns `EPI_EXIT_FAILURE`; a last `catch (const std::exception &e)`
    prints `"Unexpected exception caught :"` before the message.
-   Typical `main`: it only builds the objects (which validate their input and
    throw) and runs them.

    ```cpp
    int main(int argc, char **argv)
    {
        try {
            const <Args> args(argc, argv);
            <Program> program(args);
            program.run();
        } catch (const <Name>Exception &e) {
            std::cerr << e.what() << '\n';
            return EPI_EXIT_FAILURE;
        } catch (const std::exception &e) {
            std::cerr << "Unexpected exception caught :" << e.what() << '\n';
            return EPI_EXIT_FAILURE;
        }
        return EPI_EXIT_SUCCESS;
    }
    ```

### 8.6 Deliberate choices (never flag in audits)

-   One `catch` per exception type in `main`.
-   Every used header included explicitly.
-   `// TODO` comments describe what must happen, not the architecture.
-   Doxygen postponed until the code is stable.

---

## 9. Testing

### 9.1 Approach

-   **TDD**: tests are specified before the features.
-   **Unit tests** with **Criterion**, in `tests/<Thing>Tests.cpp`:

    ```cpp
    #include <criterion/criterion.h>
    #include "<Module>/<Class>.hpp"

    Test(<suite>, <case>) {
        cr_assert_<...>(...);
    }
    ```

    No naming convention for suites and cases yet: they only have to be
    understandable.
-   **Functional tests** run the binaries and compare their exact output, the
    way an automated grader does.
-   Coverage with gcovr via `make tests_run`.
-   Tests follow the same coding style as the sources, even though the lint
    targets do not check `tests/` yet. Making the tests clang-tidy-able is a
    possible future change.

### 9.2 Determinism

Output that tests compare must be reproducible: no true randomness (use a
deterministic function such as `std::hash`), no dependency on real waiting
when a test mode exists. Programs that interact with time or the network
provide a test mode that runs the logic without the network and prints delays
instead of waiting.

### 9.3 `test_prerequisites_list.md`

The TDD spec for CI, at the root. Check it before implementing any feature,
and update it when a design decision adds a testable rule.

-   `# TESTS FOR CI`, then `##` sections per area (building, coding style,
    program start-up, commands, input parsing, main loop, ...) and `###`
    sub-sections.
-   Exact console messages in double quotes, one per line.
-   One test case per line, starting with `-> `; the expected behaviour after
    the case or on the next indented line.
-   Edge cases listed exhaustively (none, one, many, the limit, invalid,
    repeated...).

---

## 10. Git and GitHub

### 10.1 Conventional commits

The user follows [Conventional Commits](https://gist.github.com/qoomon/5dfcdf8eec66a051ecd85625518cfd13):

```
<type>(<optional scope>): <description>

<optional body>

<optional footer>
```

Types (use exactly these spellings: `docs`, not `doc`; `test`, not `tests`):

-   Changes relevant to the API or UI:
    -   `feat`: add, adjust or remove a feature of the API or UI.
    -   `fix`: fix an API or UI bug of a preceding `feat` commit.
-   `refactor`: rewrite or restructure code without altering API or UI
    behaviour.
    -   `perf`: a special `refactor` that specifically improves performance.
-   `style`: code style only (white-space, formatting, missing semicolons), no
    behaviour change.
-   `test`: add missing tests or correct existing ones.
-   `docs`: changes that exclusively affect documentation.
-   `build`: build-related components (build tools, dependencies, project
    version, Makefile...).
-   `ops`: operational aspects (infrastructure, deployment scripts, CI/CD,
    backups, monitoring, recovery...).
-   `chore`: miscellaneous tasks (initial commit, `.gitignore`...).

Scopes: optional, defined per project; never an issue identifier.

Breaking changes: `!` before the `:` (`feat(api)!: remove status endpoint`),
described in the footer if the description is not enough.

Descriptions are lowercase, imperative or past tense as the user writes them,
and may mention the issue/milestone they complete.

### 10.2 Committing

-   Claude commits and pushes **only when the user asks**. The user usually
    commits and pushes themselves.
-   Never commit gitignored files (root `CLAUDE.md`, `TODO.md`, `tmp/`,
    `*_review.md`).

### 10.3 Milestones, issues and the GitHub Project

-   Work is planned in GitHub milestones named `<type>/<name>` with the commit
    types (`build/stable_cpp_file_tree`, `ops/functionnal_testing`,
    `feat/<feature>`...), plus a `bonus` milestone for extra features.
    Milestones have deadlines.
-   Features are tracked as GitHub issues inside milestones, organised in a
    GitHub Project; out-of-scope ideas raised during reviews become issues in
    `bonus`.
-   Typical order for a 3-week project: stable file tree and Makefile (days
    1-2), functional testing (1-2), main features (3-18), quality assurance
    and bonuses (19-21). The README's roadmap table mirrors it.
-   **`gh` is read-only for Claude.** Claude may use the `gh` CLI to read
    issues, milestones, deadlines and the Project when it helps (e.g. to check
    what a milestone still contains). Claude never creates, edits, comments
    on, closes or deletes anything on GitHub.

### 10.4 Attribution

When Claude drafted part of a commit, end the message with:

```
Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
```

Pull request descriptions end with:

```
🤖 Generated with [Claude Code](https://claude.com/claude-code)
```

### 10.5 `.gitignore`

Ignores: binaries (and `.debug`), `crit_tests`, `debugObjs/`, `*.gcda`,
`*.gcno`, `.coverage.txt`, `docs/html/`, objects and libraries,
`compile_commands.json`, `tmp/`, `*.tmp`, `*.log`, `*.bak`, `*.swp`,
`.cache/`, `/CLAUDE.md` (rooted, so this standard is versioned), `TODO.md`,
`*_review.md` (working review files, see 2.3 and 2.4). Use rooted patterns
(`/name`) whenever only the root file must be ignored.
