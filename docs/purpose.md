# Purpose

Set by the project owner on 2026-12-29, as the architectural purpose of this initiative. *The Portuguese text below is the original; the English one is our translation.*

> **To turn the fragmented evolution of the CRT of AROS into a coherent architectural evolution.**

We do not mean to bring in a new paradigm of operating system. We want to understand the direction that AROS itself has taken in its history, recognize the intentions behind its changes, and overcome the obstacles of circumstance that led to fragmented mechanisms, displaced responsibilities and compensating solutions.

The separation of access, identity, state and the lifetime of resources is to be judged in this perspective, seeking to restore the modular coherence of the components.

Simplification will be a natural consequence of that coherence, and not a quantitative aim of its own.

The archaeology, the parallels with other implementations and our three experimental lines are instruments to ground this evolution. None of them is an oracle.

Our commitment is to give form to the potential of AROS to evolve, with the means available in 2026, by a coherent architecture, guarantees that can be verified, and respect for the nature of the operating system.

## Original

> Transformar a evolução fragmentada do CRT do AROS em uma evolução arquitetural coerente.
>
> Não pretendemos introduzir um novo paradigma de sistema operacional, mas compreender a direção que o próprio AROS percorreu ao longo de sua história, reconhecer as intenções que motivaram suas mudanças e superar os obstáculos circunstanciais que resultaram em mecanismos fragmentados, responsabilidades deslocadas e soluções compensatórias.
>
> A separação entre acesso, identidade, estado e tempo de vida dos recursos deve ser avaliada nessa perspectiva, buscando restabelecer a coerência modular dos componentes.
>
> A simplificação será consequência natural dessa coerência, e não um objetivo quantitativo independente.
>
> A arqueologia, os paralelos com outras implementações e nossas três vertentes experimentais constituem instrumentos para fundamentar essa evolução. Nenhum deles é um oráculo.
>
> Nosso compromisso é materializar o potencial evolutivo do AROS com os meios disponíveis em 2026, mediante uma arquitetura coerente, garantias verificáveis e respeito à natureza do sistema operacional.

## Complement: coherence has to show in the implementation

Added by the project owner on 2026-12-29. *Our translation; the original follows.*

> The adequacy of the architecture should show in the ease with which its responsibilities and guarantees are given form in the implementation. It is not enough to demonstrate that the organization can represent every case; we expect it to make the construction of right behaviour natural.
>
> If each guarantee demands special mechanisms, exceptions or new compensations, that is a sign to be understood, for we may be merely rearranging the complexity that exists.
>
> I propose neither a quantitative metric nor a new criterion of elimination, but a perspective to guide the evolution and the judgement of the architecture.
>
> The coherence we seek should translate into simplicity of implementation, maintenance and evolution.

**Original**

> A adequação da arquitetura deverá se manifestar na facilidade com que suas responsabilidades e garantias são concretizadas na implementação. Não basta demonstrar que a organização consegue representar todos os casos; esperamos que ela torne natural a construção dos comportamentos corretos.
>
> Se cada garantia exigir mecanismos especiais, exceções ou novas compensações, isso constitui um indício a ser compreendido, pois podemos estar apenas reorganizando a complexidade existente.
>
> Não proponho uma métrica quantitativa nem um novo critério eliminatório, mas uma perspectiva para orientar a evolução e o julgamento da arquitetura.
>
> A coerência que buscamos deve se traduzir em simplicidade de implementação, manutenção e evolução.

## Where it is worked out

*Ours, and open to refutation; not part of the purpose:* [a coherent C library](coherent-crt.md), the organization proposed; [compromises to overcome](compromises-to-overcome.md); [what was possible then and now](possible-then-possible-now.md); [parallels by question](parallels-by-question.md); [the three lines](convergence.md). The [contract](step-5-contract.md) and the [principles](../AGENTS.md#principle-of-investigation-and-development) stay in force unchanged.
