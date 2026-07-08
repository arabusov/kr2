.char \[*a] \f[S]\[*a]\fP
.char \[*b] \f[S]\[*b]\fP
.char \[*g] \f[S]\[*g]\fP
.char \[*e] \f[S]\[*e]\fP
.TL
A parser for the C programming language
.AU
A. Rabusov
.DT Jun, 26, 2026
.AB
This notes describes my exercises in attempts to implement a parser for the C
programming language.
.AE
.NH
Grammar
.LP
While one could take an existing parser, or generate one using
.CW "yacc",
I would like to focus on clarity of the implementation, rather on it's
efficiency or other metrics. A from-scratch implementation suits best for this
goal.
.PP
I follow the grammar description in [1] and parsing techniques from [2].
We start our exercise with
.I "primary"
and
.I "lvalue"
non-terminals and substitute the remaining with terminals. I'll repeat the
grammar here:
.DS
\fIprimary:
	\0identifier
	\0constant
	\0string
	\0\fC(\fIexpression \fC)
	\0\fIprimary \fC(\fIexpression-list\s-2\dopt\u\s+2 \fC)
	\0\fIprimary \fC[\fIexpression \fC]\fI
	\0\fIlvalue \fC.\fIidentifier
	\0primary \fC->\fIidentifier\fR
.DE
.DS
\fIlvalue:
	\0identifier
	\0primary \fC[ \fIexpression \fC]
	\0\fIlvalue \fC. \fIidentifier
	\0primary \fC-> \fIidentifier
	\0\fC* \fIexpression
	\0\fC( \fIlvalue \fC)\fR
.DE
.PP
We could shorten this notation by using capitalized italics for non-terminals
and monospace or lowercase italics for terminals, reformulating the same
grammar will be in the following manner:
.2C
.DS
\fIP	\[->]	i  | c | s | \fC(\fIe \fC)\fI
	|	P \fC(\fIEL\s-2\dopt\u\s+2 \fC)\fI
	|	P \fC[\fIe \fC]\fI
	|	L \fC. \fIi
	|	P \fC-> \fIi
.DE
.DS
\fIL	\[->]	i  | \fC*\fIe
	|	P \fC[\fIe \fC]\fI
	|	L \fC. \fIi
	|	P \fC-> \fIi
	|	\fC(\fIL \fC)\fR
.DE
.1C
where \fIi, c, s, e \fR are essentially terminals alongside with operators and
delimiters, \fIlvalue\fR is denoted as \fIL\fR, and \fIprimary\fR is denoted as
\fIP\fR.
.PP
This grammar contains immediate left recursion (rule No. 3 for \fIlvalue\fR
and rules 5, 6, and 8 for \fIprimary\fR) which causes an infinite recursion in a
straightforward implementation of the predictive parser.  To eliminate the
immediate recursion we could use a substitution from [2], Sec. 2.5, p. 50:
.DS
\fIA \[->] \[*g] R
R \[->] \[*a] R | \[*b] R | \[*e]\fR,
.DE
where \fIA\fR is a non-terminal with the productions
.DS
\fIA \[->] A\[*a] | A\[*b]\fR.
.DE
.PP
We eliminate left recursion using the algorithm 4.1 from [2], Sec.  4.3, p.
177\s-2\u*\d\s+2.
.FS *
It seems there is a couple of typos on the p. 177. The line 8 should read
\*[Q]Grammar \fIG\fR with no cycles or \[*e] production,\*[U] and the line 16
should read \*[Q]the production \fIA\s-2\di\u\s+2 \[->]\[*d]\s-2\d1\u\s+2\[*g]  |
\[*d]\s-2\d2\u\s+2\[*g]  | ...  | \[*d]\s-2\dk\u\s+2\[*g].\*[U]
.FE
First, we order the non-terminals with \fIL\fR being the first and \fIP\fR
being the second. The \fIL\fR production need to undergo the elimination of
the immediate left recursion:
.DS
\fIL	\[->]	i RL | \fC*\fIe RL
	|	P \fC[\fIe \fC] \fIRL
	|	P \fC-> \fIi RL
	|	\fC(\fIL \fC)\fI RL\fR
\fIRL	\[->]	\fC. \fIi RL | \[*e]
.DE
.PP
Then, we need to eliminate the left recursion for \fIP\fR.  First, we replace
the only production of \fIP\fR containing \fIL\fR by expanding \fIL\fR:
.DS
\fIP	\[->]	i  | c | s | \fC(\fIe \fC)\fI
	|	P \fC(\fIEL\s-2\dopt\s+2\u \fC)\fI
	|	P \fC[\fIe \fC]\fI
	|	i RL \fC\.\fI i | \fC*\fI e RL \fC\. \fIi
	|	P \fC[\fIe \fC]\fI RL \fC\. \fIi
	|	P \fC-> \fIi RL \fC. \fIi
	|	\fC(\fIL \fC)\fI RL \fC. \fIi
	|	P \fC-> \fIi

.DE
.PP
We extend the \fIP\fR non-terminal productions with two additional non-terminals
and their productions. We use the \fIRP\fR symbol for the \*[Q]rest\*[U] of the
\fIP\fR and \fIRL\fR for the \*[Q]rest\*[U] of \fIL\fR. Additionally, we add an
extra non-terminal \fIPt\fR just to shorten the notation as its productions are
terminals only.
.DS
\fIRP	\[->]	\fC(\fI EL\s-2\dopt\s+2\u \fC) \fIRP
	|	\fC[\fI e \fC]\fI RP
	|	\fC[\fI e \fC]\fI RL \fC\. \fIi RP
	|	\fC-> \fIi RL \fC. \fIi RP
	|	\fC-> \fIi RP
	|	\[*e]
.DE
.DS
\fIP	\[->]	i  RP | c RP | s RP | \fC(\fIe \fC)\fI RP
	|	\fC(\fIEL\s-2\dopt\s+2\u \fC)\fI RP
	|	\fC[\fIe \fC]\fI RP
	|	i RL \fC\.\fI i RP | \fC*\fI e RL \fC\. \fIi RP
	|	\fC[\fIe \fC]\fI RL \fC\. \fIi RP
	|	\fC-> \fIi RL \fC. \fIi RP
	|	\fC(\fIL \fC)\fI RL \fC. \fIi RP
	|	\fC-> \fIi RP
.DE
.PP
For testing purposes, we implement the predictive parser with the start symbol
of the grammar be in the following form:
.DS
\fIS \[->] L \fC\'\\n\'\fI | S L\fR
.DE
Now we need to left-factor the grammar. We start with \fIL\fR and \fIRL\fR,
.DS
\fIL	\[->]	i RL
	|	\fC*\fIe RL
	|	P LF 
	|	\fC(\fIL \fC)\fI RL\fR
\fIRL	\[->]	\fC. \fIi RL | \[*e]
\fILF	\[->]	\fC[\fIe \fC] \fIRL | \fC-> \fIi RL
.DE
and continue with \fIP\fR and \fIRP\fR:
.DS
\fIRP	\[->]	\fC(\fI EL\s-2\dopt\s+2\u \fC) \fIRP
	|	\fC[\fI e \fC] \fIRPF
	|	\fC-> \fIi RPF
	|	\[*e]
\fIRPF	\[->]	RP
	|	RL \fC\. \fIi RP\fR
.DE
We re-use \fIRPF\fR in \fIP\fR:
.DS
\fIP	\[->]	i  RPF | c RP | s RP
	|	\fC(\fI PF
	|	\fC*\fI e RL \fC\. \fIi RP
	|	\fC[\fIe \fC]\fI RPF
	|	\fC-> \fIi RPF
\fIPF	\[->]	\fIe \fC)\fI RP
	|	\fIEL\s-2\dopt\s+2\u \fC)\fI RP
	|	\fIL \fC)\fI RL \fC. \fIi RP
.DE
For the start symbol, no left-factoring is needed.
.PP
Even after formally left-factoring the grammar it remains ambiguous. We'll
implement a parser in C and find some examples of input strings, which shall be
falsely rejected by the parser.
.NH
Predictive parser implementation
.LP
We begin with the scanner. We accept the following symbols as terminals:
\fC(\fR, \fC)\fR, \fC[\fR, \fC]\fR, \fC-\fR, \fC*\fR, \fC.\fR, \fCi\fR, \fCc\fR,
\fCs\fR, \fCe\fR, \fCEOF\fR, and \fC\\n\fR. We implement input buffer to be able
to rewind the input to have multiple paths throughout the parse tree.
.PP
The implementation falsely rejects the following string: \fCi-i\fR (this string
shall be accepted, because the first \fCi\fR can be reduced to \fIP\fR according
to the first rule of the \fIprimary\fR non-terminal, and the resulting form can
be reduced to \fIL\fR according to the fourth rule of \fIlvalue\fR
non-terminal). The reason why this sentence is rejected lies in the remaining
ambiguities in the grammar.
.NH
Operator-precedence parsing
.LP
Let's try to approach the C grammar from a different angle. What if we could
succeed by implementing a bottom-up parser? The simplest one in the
operator-precedence parsing, so let's try to re-formulate the grammar of
\fIexpression\fR, \fIprimary\fR, and \fIlvalue\fR to make it suitable for the
operator-precedence parsing technique.
.PP
First, we won't implement the \fC(\fI type-name \fC)\fR unary operator for now.
.NH
Bottom-up parser implementation
.LP
We begin with implementing a shift-reduce parser for the grammar from Example
4.22 from [2].
.PP
.NH
Literature
.LP
.IP [1]
Brian W. Kernighan and Dennis M. Ritchie: The C Programming Language;
PRENTICE-HALL, INC., Englewood Cliffs, New Jersey (1978), (APPENDIX A, 18, pp.
214-219)
.IP [2]
Alfred V. Aho, Ravi Sethi, and Jeffrey D. Ullman: Compilers: Principles,
Techniques, and Tools; ADDISON-WESLEY PUBLISHING COMPANY (1986), (Chapter 2, 4)
