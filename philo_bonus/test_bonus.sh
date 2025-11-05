#!/bin/bash

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

echo -e "${BLUE}╔════════════════════════════════════════════╗${NC}"
echo -e "${BLUE}║   BONUS - Verificação de Processos       ║${NC}"
echo -e "${BLUE}╚════════════════════════════════════════════╝${NC}"
echo ""

# Teste 1: Verifica se cria processos (não threads)
echo -e "${YELLOW}[1/3] Verificando se usa processos ao invés de threads...${NC}"
./philo_bonus 5 800 200 200 &
PID=$!
sleep 1

# Conta processos filhos
CHILD_COUNT=$(pgrep -P $PID | wc -l)

if [ $CHILD_COUNT -ge 5 ]; then
    echo -e "${GREEN}✅ PASSOU - $CHILD_COUNT processos criados${NC}"
else
    echo -e "${RED}❌ FALHOU - Apenas $CHILD_COUNT processos (esperado 5+)${NC}"
fi

kill -9 $PID 2>/dev/null
wait $PID 2>/dev/null

echo ""

# Teste 2: Verifica se semáforos são limpos
echo -e "${YELLOW}[2/3] Verificando limpeza de semáforos...${NC}"
./philo_bonus 3 800 200 200 3 > /dev/null 2>&1

# Checa se semáforos existem após execução
if ls /dev/shm/sem.* 2>/dev/null | grep -q "forks\|write\|death"; then
    echo -e "${RED}❌ FALHOU - Semáforos não foram limpos!${NC}"
    ls /dev/shm/sem.* 2>/dev/null | grep -E "forks|write|death"
else
    echo -e "${GREEN}✅ PASSOU - Semáforos limpos corretamente${NC}"
fi

echo ""

# Teste 3: Verifica zombie processes
echo -e "${YELLOW}[3/3] Verificando processos zumbis...${NC}"
timeout 3s ./philo_bonus 5 800 200 200 > /dev/null 2>&1
sleep 1

ZOMBIES=$(ps aux | grep -i defunct | grep philo_bonus | wc -l)

if [ $ZOMBIES -eq 0 ]; then
    echo -e "${GREEN}✅ PASSOU - Sem processos zumbis${NC}"
else
    echo -e "${RED}❌ FALHOU - $ZOMBIES processos zumbis detectados${NC}"
    ps aux | grep -i defunct | grep philo_bonus
fi

echo ""
echo -e "${BLUE}╔════════════════════════════════════════════╗${NC}"
echo -e "${BLUE}║         Verificação Concluída             ║${NC}"
echo -e "${BLUE}╚════════════════════════════════════════════╝${NC}"