# Instalar MPI

## Actualizar sistema
``` bash
sudo apt update
sudo apt upgrade
```

## Instalar MPI
``` bash
sudo apt install libopenmpi-dev
```

## Verificar instalacion
``` bash
mpiexec --version
mpicc --version
mpiexec -n 4 hostname
```

## Instalar MPI
``` bash
sudo apt install mpich libmpich.dev
```