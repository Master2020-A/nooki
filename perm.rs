derive(Clone, Debug, PartialEq, Eq, Hash)]
pub struct Perm {
    images: Vec<u32>,
}
impl Perm {
    /// Construye la permutación identidad de grado n.
    pub fn identity(n: usize) -> Self {
        Perm { images: (0..n as u32).collect() }
    }
    /// Construye una permutación a partir de un vector de imágenes.
    /// Devuelve `None` si el vector no es una permutación de 0..n.
    pub fn from_images(images: Vec<u32>) -> Option<Self> {
        let n = images.len();
        let mut seen = vec![false; n];
        for &x in &images {
            let x = x as usize;
            if x >= n || seen[x] {
                return None;
            }
            seen[x] = true;
        }
        Some(Perm { images })
    }
    /// Grado de la permutación.
    pub fn degree(&self) -> usize {
        self.images.len()
    }
    /// Imagen del punto i.
    pub fn apply(&self, i: usize) -> usize {
        self.images[i] as usize
    }
}
